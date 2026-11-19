const mqtt = require("../.node-red-runtime/node_modules/mqtt");

const broker = "mqtt://broker.hivemq.com:1883";
const topics = {
  command: "huit/2026/nhom25/detai52/store/command",
  data: "huit/2026/nhom25/detai52/store/data",
  notification: "huit/2026/nhom25/detai52/store/notification",
};

const client = mqtt.connect(broker, {
  clientId: `Verify-Nhom25-${Date.now()}`,
  clean: true,
});

let commandOk = false;
let automationOk = false;
let finishing = false;

const timeout = setTimeout(() => {
  console.error("KHONG DAT: Het thoi gian cho MQTT/Node-RED.");
  client.end(true, () => process.exit(1));
}, 15000);

function finishIfComplete() {
  if (finishing || !commandOk || !automationOk) return;
  finishing = true;

  // Dua bo nho Node-RED ve trang thai an toan sau phep thu.
  client.publish(
    topics.data,
    JSON.stringify({
      current: 0,
      in: 0,
      out: 0,
      denied: 0,
      max: 5,
      status: "an_toan",
      gate_open: true,
    }),
  );

  clearTimeout(timeout);
  console.log("DAT: Node-RED gui lenh MQTT thanh cong.");
  console.log("DAT: Node-RED nhan du lieu va tao canh bao tu dong thanh cong.");
  setTimeout(() => client.end(false, () => process.exit(0)), 500);
}

client.on("connect", async () => {
  console.log("Da ket noi HiveMQ, dang kiem thu hai chieu...");
  await client.subscribeAsync([topics.command, topics.notification]);

  const response = await fetch("http://127.0.0.1:1880/inject/cmd_get_status", {
    method: "POST",
  });
  if (!response.ok) {
    throw new Error(`Node-RED Inject HTTP ${response.status}`);
  }

  // 4/5 = 80%, kich hoat quy tac CANH BAO: Sap day.
  client.publish(
    topics.data,
    JSON.stringify({
      current: 4,
      in: 4,
      out: 0,
      denied: 0,
      max: 5,
      status: "canh_bao",
      gate_open: true,
    }),
  );
});

client.on("message", (topic, payload) => {
  const text = payload.toString();
  console.log(`${topic}: ${text}`);

  if (topic === topics.command) {
    try {
      const command = JSON.parse(text);
      if (command.token === "nhom25-demo-52" && command.command === "get_status") {
        commandOk = true;
      }
    } catch {
      // Command khong dung dinh dang xac thuc se duoc firmware tu choi.
    }
  }
  if (topic === topics.notification && text.includes("CANH BAO")) {
    automationOk = true;
  }
  if (!finishing) finishIfComplete();
});

client.on("error", (error) => {
  clearTimeout(timeout);
  console.error(error.message);
  client.end(true, () => process.exit(1));
});

process.on("unhandledRejection", (error) => {
  clearTimeout(timeout);
  console.error(error.message);
  client.end(true, () => process.exit(1));
});
