const fs = require("fs");
const path = require("path");
const mqtt = require("../.node-red-runtime/node_modules/mqtt");

const TOKEN = "nhom25-demo-52";
const ROOT = "huit/2026/nhom25/detai52/store/";
const logLines = [];

function log(message) {
  const line = `${new Date().toISOString()} ${message}`;
  logLines.push(line);
  console.log(line);
}

function saveLog() {
  const output = path.join(__dirname, "..", "MinhChung", "minh_chung_tuan_4_mqtt.log");
  fs.writeFileSync(output, `${logLines.join("\n")}\n`, "utf8");
  return output;
}

function waitForMessage(client, topic, predicate, timeoutMs = 12000) {
  return new Promise((resolve, reject) => {
    const timer = setTimeout(() => {
      client.off("message", handler);
      reject(new Error(`Het thoi gian cho ${topic}`));
    }, timeoutMs);

    function handler(receivedTopic, payload) {
      if (receivedTopic !== topic) return;
      const text = payload.toString();
      if (!predicate(text)) return;
      clearTimeout(timer);
      client.off("message", handler);
      resolve(text);
    }

    client.on("message", handler);
  });
}

function publishAuthorized(client, command) {
  client.publish(`${ROOT}command`, JSON.stringify({
    token: TOKEN,
    command,
    source: "week4-verifier",
  }));
}

async function main() {
  const client = mqtt.connect("mqtt://broker.hivemq.com:1883", {
    clientId: `Week4-Nhom25-${Date.now()}`,
    clean: true,
    reconnectPeriod: 1000,
  });

  try {
    await new Promise((resolve, reject) => {
      client.once("connect", resolve);
      client.once("error", reject);
    });
    await client.subscribeAsync([`${ROOT}data`, `${ROOT}event`, `${ROOT}alert`]);
    log("DAT 1/4: Ket noi broker va Subscribe telemetry/event/alert thanh cong.");

    const telemetryPromise = waitForMessage(client, `${ROOT}data`, (text) => {
      try { return Number.isFinite(JSON.parse(text).uptime_ms); }
      catch { return false; }
    });
    publishAuthorized(client, "get_status");
    const baselineText = await telemetryPromise;
    const baseline = JSON.parse(baselineText);
    log(`DAT 2/4: Publish command co token va nhan telemetry. uptime_ms=${baseline.uptime_ms}.`);

    const deniedPromise = waitForMessage(
      client,
      `${ROOT}alert`,
      (text) => text.includes("UNAUTHORIZED_COMMAND"),
    );
    client.publish(`${ROOT}command`, "get_status");
    await deniedPromise;
    log("DAT 3/4: ESP32 tu choi command khong co token.");

    const reconnectAlertPromise = waitForMessage(
      client,
      `${ROOT}alert`,
      (text) => text.includes("RECONNECT_TEST"),
    );
    publishAuthorized(client, "test_mqtt_reconnect");
    await reconnectAlertPromise;

    const recoveredText = await waitForMessage(client, `${ROOT}data`, (text) => {
      try { return JSON.parse(text).uptime_ms > baseline.uptime_ms; }
      catch { return false; }
    }, 15000);
    const recovered = JSON.parse(recoveredText);
    log(`DAT 4/4: ESP32 tu ket noi lai MQTT va tiep tuc Publish. uptime_ms=${recovered.uptime_ms}.`);

    const output = saveLog();
    console.log(`MINH CHUNG: ${output}`);
    client.end(false, () => process.exit(0));
  } catch (error) {
    log(`KHONG DAT: ${error.message}`);
    const output = saveLog();
    console.error(`MINH CHUNG: ${output}`);
    client.end(true, () => process.exit(1));
  }
}

main();

