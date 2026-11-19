const fs = require("fs");
const path = require("path");
const mqtt = require("../.node-red-runtime/node_modules/mqtt");

const ROOT = "huit/2026/nhom25/detai52/store/";
const TOKEN = "nhom25-demo-52";
const lines = [];

function log(message) {
  const line = `${new Date().toISOString()} ${message}`;
  lines.push(line);
  console.log(line);
}

function saveLog() {
  const output = path.join(__dirname, "..", "MinhChung", "minh_chung_tuan_6_auth.log");
  fs.writeFileSync(output, `${lines.join("\n")}\n`, "utf8");
  return output;
}

function waitFor(client, topic, predicate, timeoutMs = 10000) {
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

async function main() {
  const client = mqtt.connect("mqtt://broker.hivemq.com:1883", {
    clientId: `Week6-Nhom25-${Date.now()}`,
    clean: true,
  });

  try {
    await new Promise((resolve, reject) => {
      client.once("connect", resolve);
      client.once("error", reject);
    });
    await client.subscribeAsync([`${ROOT}command`, `${ROOT}data`, `${ROOT}alert`]);

    const dashboardData = waitFor(client, `${ROOT}data`, (text) => {
      try { return Number.isFinite(JSON.parse(text).uptime_ms); }
      catch { return false; }
    });
    client.publish(`${ROOT}command`, JSON.stringify({
      token: TOKEN,
      command: "get_status",
      source: "dashboard-3d",
    }));
    await dashboardData;
    log("DAT 1/3: Command da xac thuc tu dashboard duoc ESP32 chap nhan.");

    const nodeRedCommand = waitFor(client, `${ROOT}command`, (text) => {
      try {
        const value = JSON.parse(text);
        return value.token === TOKEN && value.command === "get_status" && value.source === "node-red";
      } catch { return false; }
    });
    const nodeRedData = waitFor(client, `${ROOT}data`, (text) => {
      try { return Number.isFinite(JSON.parse(text).uptime_ms); }
      catch { return false; }
    });
    const response = await fetch("http://127.0.0.1:1880/inject/cmd_get_status", { method: "POST" });
    if (!response.ok) throw new Error(`Node-RED Inject HTTP ${response.status}`);
    await nodeRedCommand;
    await nodeRedData;
    log("DAT 2/3: Node-RED gan token, ESP32 nhan command va tra telemetry.");

    const denied = waitFor(
      client,
      `${ROOT}alert`,
      (text) => text.includes("UNAUTHORIZED_COMMAND"),
    );
    client.publish(`${ROOT}command`, JSON.stringify({
      token: "sai-token",
      command: "reset",
      source: "unauthorized-test",
    }));
    await denied;
    log("DAT 3/3: ESP32 tu choi command sai token va phat alert.");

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
