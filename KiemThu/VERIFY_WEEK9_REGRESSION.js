const fs = require("fs");
const path = require("path");
const mqtt = require("../.node-red-runtime/node_modules/mqtt");

const BROKER = "mqtt://broker.hivemq.com:1883";
const ROOT = "huit/2026/nhom25/detai52/store/";
const TOKEN = "nhom25-demo-52";
const TOPIC = {
  command: `${ROOT}command`,
  data: `${ROOT}data`,
  event: `${ROOT}event`,
  alert: `${ROOT}alert`,
  notification: `${ROOT}notification`,
  commandResponse: `${ROOT}command/response`,
  deviceStatus: `${ROOT}device/status`,
};
const LOG_FILE = path.join(__dirname, "..", "MinhChung", "minh_chung_tuan_9_regression.log");

const lines = [];
let passed = 0;
let failed = 0;

function log(message) {
  const line = `${new Date().toISOString()} ${message}`;
  lines.push(line);
  console.log(line);
}

function saveLog() {
  fs.writeFileSync(LOG_FILE, `${lines.join("\n")}\n`, "utf8");
}

function parseJson(text) {
  try {
    return JSON.parse(text);
  } catch {
    return null;
  }
}

function waitFor(client, topic, predicate, timeoutMs = 12000) {
  return new Promise((resolve, reject) => {
    const timer = setTimeout(() => {
      client.off("message", handler);
      reject(new Error(`Het thoi gian cho ${topic}`));
    }, timeoutMs);

    function handler(receivedTopic, payload) {
      if (receivedTopic !== topic) return;
      const text = payload.toString();
      let accepted = false;
      try {
        accepted = predicate(text);
      } catch {
        accepted = false;
      }
      if (!accepted) return;
      clearTimeout(timer);
      client.off("message", handler);
      resolve(text);
    }

    client.on("message", handler);
  });
}

function command(client, value, source = "week9-regression") {
  client.publish(TOPIC.command, JSON.stringify({
    token: TOKEN,
    command: value,
    source,
  }));
}

async function getStatus(client, predicate = () => true, timeoutMs = 12000) {
  const response = waitFor(client, TOPIC.data, (text) => {
    const data = parseJson(text);
    return data && Number.isFinite(data.uptime_ms) && predicate(data);
  }, timeoutMs);
  command(client, "get_status");
  return parseJson(await response);
}

async function waitForIdle(client, predicate = () => true, timeoutMs = 12000) {
  return parseJson(await waitFor(client, TOPIC.data, (text) => {
    const data = parseJson(text);
    return data && data.fsm === "IDLE" && !data.sensor_a && !data.sensor_b && predicate(data);
  }, timeoutMs));
}

async function runCase(id, name, action) {
  try {
    const detail = await action();
    passed++;
    log(`DAT ${id}: ${name}${detail ? ` | ${detail}` : ""}`);
  } catch (error) {
    failed++;
    log(`KHONG DAT ${id}: ${name} | ${error.message}`);
    throw error;
  }
}

async function restoreSafeState(client) {
  try {
    command(client, "set_max:5");
    await new Promise((resolve) => setTimeout(resolve, 250));
    const resetData = waitFor(client, TOPIC.data, (text) => {
      const data = parseJson(text);
      return data && data.current === 0 && data.in === 0 && data.out === 0 &&
        data.denied === 0 && data.max === 5;
    }, 8000);
    command(client, "reset");
    await resetData;
    log("DON DEP: Da dua ESP32 ve 0/5, bo dem bang 0, trang thai an toan.");
  } catch (error) {
    log(`CANH BAO DON DEP: ${error.message}`);
  }
}

async function main() {
  const client = mqtt.connect(BROKER, {
    clientId: `Week9-Nhom25-${Date.now()}`,
    clean: true,
    reconnectPeriod: 1000,
  });

  try {
    await new Promise((resolve, reject) => {
      client.once("connect", resolve);
      client.once("error", reject);
    });
    await client.subscribeAsync(Object.values(TOPIC).filter((topic) => topic !== TOPIC.command));

    await runCase("TC01", "Ket noi HiveMQ va subscribe cac kenh he thong", async () => {
      return "data/event/alert/notification/command-response/device-status";
    });

    await runCase("TC02", "Reset ve trang thai khoi tao", async () => {
      command(client, "set_max:5");
      await new Promise((resolve) => setTimeout(resolve, 200));
      const response = waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.current === 0 && data.in === 0 && data.out === 0 &&
          data.denied === 0 && data.max === 5 && data.status === "an_toan";
      });
      command(client, "reset");
      const data = parseJson(await response);
      return `current=${data.current}, max=${data.max}, status=${data.status}`;
    });

    await runCase("TC03", "Khong cho ra khi cua hang dang rong", async () => {
      const ignored = waitFor(client, TOPIC.alert, (text) => text.includes("SIMULATION_OUT_IGNORED"));
      command(client, "simulate_out");
      await ignored;
      const data = await getStatus(client, (value) => value.current === 0 && value.out === 0);
      return `current=${data.current}, total_out=${data.out}`;
    });

    await runCase("TC04", "Chi PIR A kich hoat thi timeout va khong dem", async () => {
      command(client, "simulate_timeout_a");
      await waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.fsm === "A_FIRST" && data.current === 0 && data.in === 0 && data.out === 0;
      }, 5000);
      const data = await waitForIdle(client, (value) => value.current === 0 && value.in === 0 && value.out === 0, 12000);
      return `fsm=${data.fsm}, bo dem khong doi`;
    });

    await runCase("TC05", "Chi PIR B kich hoat thi timeout va khong dem", async () => {
      command(client, "simulate_timeout_b");
      await waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.fsm === "B_FIRST" && data.current === 0 && data.in === 0 && data.out === 0;
      }, 5000);
      const data = await waitForIdle(client, (value) => value.current === 0 && value.in === 0 && value.out === 0, 12000);
      return `fsm=${data.fsm}, bo dem khong doi`;
    });

    await runCase("TC06", "Chuoi A -> B dem mot luot vao", async () => {
      const eventPromise = waitFor(client, TOPIC.event, (text) => {
        const event = parseJson(text);
        return event && event.direction === "IN" && event.current === 1 && event.in === 1;
      });
      command(client, "simulate_in");
      const event = parseJson(await eventPromise);
      await waitForIdle(client, (data) => data.current === 1 && data.in === 1);
      return `current=${event.current}, total_in=${event.in}`;
    });

    await runCase("TC07", "Chuoi B -> A dem mot luot ra", async () => {
      const eventPromise = waitFor(client, TOPIC.event, (text) => {
        const event = parseJson(text);
        return event && event.direction === "OUT" && event.current === 0 && event.out === 1;
      });
      command(client, "simulate_out");
      const event = parseJson(await eventPromise);
      await waitForIdle(client, (data) => data.current === 0 && data.out === 1);
      return `current=${event.current}, total_out=${event.out}`;
    });

    await runCase("TC08", "Thay doi gioi han suc chua tu xa", async () => {
      const response = waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.max === 2 && data.current === 0;
      });
      command(client, "set_max:2");
      const data = parseJson(await response);
      return `max=${data.max}`;
    });

    await runCase("TC09", "Dem den dung gioi han va chuyen trang thai day", async () => {
      for (let expected = 1; expected <= 2; expected++) {
        const eventPromise = waitFor(client, TOPIC.event, (text) => {
          const event = parseJson(text);
          return event && event.direction === "IN" && event.current === expected;
        });
        command(client, "simulate_in");
        await eventPromise;
        await waitForIdle(client, (data) => data.current === expected);
      }
      const data = await getStatus(client, (value) => value.current === 2 && value.max === 2 && value.status === "day");
      return `current=${data.current}/${data.max}, status=${data.status}`;
    });

    await runCase("TC10", "Tu choi luot vao khi da day", async () => {
      const deniedEvent = waitFor(client, TOPIC.event, (text) => {
        const event = parseJson(text);
        return event && event.direction === "DENIED" && event.current === 2 && event.denied === 1;
      });
      const deniedAlert = waitFor(client, TOPIC.alert, (text) => text.includes("ENTRY_DENIED"));
      command(client, "simulate_in");
      const [event] = await Promise.all([deniedEvent, deniedAlert]);
      await waitForIdle(client, (data) => data.current === 2 && data.denied === 1);
      const value = parseJson(event);
      return `current=${value.current}, denied=${value.denied}, barie=dong`;
    });

    await runCase("TC11", "Khoi phuc gioi han va trang thai an toan", async () => {
      const response = waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.max === 5 && data.current === 2 && data.status === "an_toan";
      });
      command(client, "set_max:5");
      const data = parseJson(await response);
      return `current=${data.current}/${data.max}, status=${data.status}`;
    });

    await runCase("TC12", "Tu choi command khong JSON va command sai token", async () => {
      const malformed = waitFor(client, TOPIC.alert, (text) => text.includes("Dinh dang command khong hop le"));
      const malformedResponse = waitFor(client, TOPIC.commandResponse, (text) => {
        const response = parseJson(text);
        return response && response.command === "unknown" && response.success === false;
      });
      client.publish(TOPIC.command, "reset");
      await Promise.all([malformed, malformedResponse]);

      const wrongToken = waitFor(client, TOPIC.alert, (text) => text.includes("Sai token dieu khien"));
      const wrongTokenResponse = waitFor(client, TOPIC.commandResponse, (text) => {
        const response = parseJson(text);
        return response && response.command === "reset" && response.success === false;
      });
      client.publish(TOPIC.command, JSON.stringify({
        token: "sai-token",
        command: "reset",
        source: "week9-negative-test",
      }));
      await Promise.all([wrongToken, wrongTokenResponse]);

      const data = await getStatus(client, (value) => value.current === 2 && value.denied === 1);
      return `bo dem khong bi reset, current=${data.current}`;
    });

    await runCase("TC13", "Node-RED gui command co token va tao canh bao tu dong", async () => {
      const commandSeen = new Promise(async (resolve, reject) => {
        const observer = mqtt.connect(BROKER, {
          clientId: `Week9-CommandObserver-${Date.now()}`,
          clean: true,
        });
        const timer = setTimeout(() => {
          observer.end(true);
          reject(new Error("Khong thay command tu Node-RED"));
        }, 10000);
        observer.on("connect", async () => {
          await observer.subscribeAsync(TOPIC.command);
          const response = await fetch("http://127.0.0.1:1880/inject/cmd_get_status", { method: "POST" });
          if (!response.ok) {
            clearTimeout(timer);
            observer.end(true);
            reject(new Error(`Node-RED HTTP ${response.status}`));
          }
        });
        observer.on("message", (_topic, payload) => {
          const value = parseJson(payload.toString());
          if (value && value.token === TOKEN && value.command === "get_status" && value.source === "node-red") {
            clearTimeout(timer);
            observer.end(false, resolve);
          }
        });
        observer.on("error", (error) => {
          clearTimeout(timer);
          observer.end(true);
          reject(error);
        });
      });

      const notification = waitFor(client, TOPIC.notification, (text) => text.includes("CANH BAO"));
      client.publish(TOPIC.data, JSON.stringify({
        current: 4,
        in: 4,
        out: 0,
        denied: 0,
        max: 5,
        status: "canh_bao",
        gate_open: true,
      }));
      await Promise.all([commandSeen, notification]);
      return "command hop le + rule CANH BAO 4/5";
    });

    await runCase("TC14", "ESP32 tu reconnect MQTT va tiep tuc publish", async () => {
      const baseline = await getStatus(client);
      const recoveredAlert = waitFor(client, TOPIC.alert, (text) => text.includes("RECONNECT_TEST_OK"), 15000);
      command(client, "test_mqtt_reconnect");
      await recoveredAlert;
      const recovered = parseJson(await waitFor(client, TOPIC.data, (text) => {
        const data = parseJson(text);
        return data && data.uptime_ms > baseline.uptime_ms;
      }, 15000));
      return `uptime ${baseline.uptime_ms} -> ${recovered.uptime_ms}`;
    });

    await restoreSafeState(client);
    log(`TONG KET: DAT ${passed}/14, KHONG DAT ${failed}/14.`);
    saveLog();
    console.log(`MINH CHUNG: ${LOG_FILE}`);
    client.end(false, () => process.exit(failed === 0 ? 0 : 1));
  } catch (error) {
    log(`DUNG KIEM THU: ${error.message}`);
    await restoreSafeState(client);
    log(`TONG KET TAM THOI: DAT ${passed}/14, KHONG DAT ${failed}/14.`);
    saveLog();
    console.error(`MINH CHUNG: ${LOG_FILE}`);
    client.end(true, () => process.exit(1));
  }
}

main();
