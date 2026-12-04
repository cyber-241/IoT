#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

// Hai PIR trong Wokwi: OUT = HIGH khi phat hien chuyen dong.
// A dat phia ngoai cua, B dat phia trong cua.
#define PIR_A_PIN 18
#define PIR_B_PIN 19
#define GREEN_LED_PIN 4
#define RED_LED_PIN 5
#define BUZZER_PIN 15
#define SERVO_PIN 13

const int SENSOR_ACTIVE_LEVEL = HIGH;
const unsigned long SENSOR_DEBOUNCE_MS = 40;
const unsigned long SEQUENCE_TIMEOUT_MS = 8000;
const unsigned long CLEAR_TIMEOUT_MS = 6000;
const int GATE_CLOSED_ANGLE = 0;
const int GATE_OPEN_ANGLE = 90;

int MAX_PEOPLE = 5;
int current_people = 0;
int total_in = 0;
int total_out = 0;
int denied_entries = 0;
bool updateLCDFlag = true;
bool gate_open = false;
bool publishStateRequested = false;

enum RemoteDemoMode {
  REMOTE_DEMO_NONE,
  REMOTE_DEMO_IN,
  REMOTE_DEMO_OUT,
  REMOTE_DEMO_A_ONLY,
  REMOTE_DEMO_B_ONLY
};
RemoteDemoMode remoteDemoMode = REMOTE_DEMO_NONE;
uint8_t remoteDemoStage = 0;
unsigned long remoteDemoNextAt = 0;
bool virtualSensorA = false;
bool virtualSensorB = false;

Servo gateServo;

enum FsmState {
  IDLE,
  A_FIRST,
  B_FIRST,
  IN_CONFIRMED,
  OUT_CONFIRMED,
  ENTRY_DENIED,
  BOTH_BLOCKED
};

FsmState fsmState = IDLE;
unsigned long fsmChangedAt = 0;

struct DebouncedSensor {
  uint8_t pin;
  bool rawActive;
  bool active;
  unsigned long rawChangedAt;
};

DebouncedSensor sensorA = {PIR_A_PIN, false, false, 0};
DebouncedSensor sensorB = {PIR_B_PIN, false, false, 0};

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

const char* TOPIC_DATA = "huit/2026/nhom25/detai52/store/data";
const char* TOPIC_EVENT = "huit/2026/nhom25/detai52/store/event";
const char* TOPIC_ALERT = "huit/2026/nhom25/detai52/store/alert";
const char* TOPIC_COMMAND = "huit/2026/nhom25/detai52/store/command";
const char* TOPIC_COMMAND_RESPONSE = "huit/2026/nhom25/detai52/store/command/response";
const char* TOPIC_BENCHMARK = "huit/2026/nhom25/detai52/store/benchmark";
const char* TOPIC_DEVICE_STATUS = "huit/2026/nhom25/detai52/store/device/status";
const char* COMMAND_TOKEN = "nhom25-demo-52";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
unsigned long lastMqttAttempt = 0;
unsigned long lastWifiAttempt = 0;
bool reconnectTestPending = false;
bool wifiPowerSaveConfigured = false;
const unsigned long PUBLISH_INTERVAL_MS = 2000;
const unsigned long MQTT_RETRY_MS = 5000;
const unsigned long WIFI_RETRY_MS = 10000;
const unsigned long POWER_BENCHMARK_PHASE_MS = 8000;
const uint16_t MQTT_BUFFER_SIZE = 768;
unsigned long lastTelemetryPublishErrorAt = 0;

enum BuzzerMode { BUZZER_IDLE, BUZZER_BEEP, BUZZER_ALARM };
BuzzerMode buzzerMode = BUZZER_IDLE;
unsigned long buzzerNextAt = 0;
uint8_t alarmStep = 0;

const uint16_t ALARM_DURATION[] = {200, 100, 200, 100, 200, 100, 800};
const uint16_t ALARM_FREQUENCY[] = {2000, 0, 2000, 0, 2000, 0, 2500};
const uint8_t ALARM_STEP_COUNT = sizeof(ALARM_DURATION) / sizeof(ALARM_DURATION[0]);

// Tra ve ten trang thai FSM hien tai de in log va gui telemetry
const char* fsmName() {
  switch (fsmState) {
    case IDLE: return "IDLE";
    case A_FIRST: return "A_FIRST";
    case B_FIRST: return "B_FIRST";
    case IN_CONFIRMED: return "IN_CONFIRMED";
    case OUT_CONFIRMED: return "OUT_CONFIRMED";
    case ENTRY_DENIED: return "ENTRY_DENIED";
    case BOTH_BLOCKED: return "BOTH_BLOCKED";
  }
  return "UNKNOWN";
}

// Xac dinh trang thai suc chua: an_toan (< MAX), day (== MAX), qua_tai (> MAX)
const char* capacityStatus() {
  if (current_people > MAX_PEOPLE) return "qua_tai";
  if (current_people == MAX_PEOPLE) return "day";
  return "an_toan";
}

// Tra ve ten che do tiet kiem dien Wi-Fi hien tai cua ESP32
const char* wifiPowerSaveModeName() {
  switch (WiFi.getSleep()) {
    case WIFI_PS_MIN_MODEM: return "WIFI_PS_MIN_MODEM";
    case WIFI_PS_MAX_MODEM: return "WIFI_PS_MAX_MODEM";
    case WIFI_PS_NONE: return "WIFI_PS_NONE";
  }
  return "WIFI_PS_UNKNOWN";
}

// Bat che do tiet kiem dien Wi-Fi Modem-sleep (chi nghi RF, CPU/PIR/MQTT van chay)
void configureWifiPowerSave() {
  // Modem-sleep chi tam nghi bo thu/phat Wi-Fi giua cac chu ky beacon.
  // CPU, hai PIR, FSM va MQTT van hoat dong; khong lam thay doi thoi gian dem.
  wifiPowerSaveConfigured = WiFi.setSleep(WIFI_PS_MIN_MODEM);

  Serial.println("\n=== CHE DO TIET KIEM NANG LUONG ===");
  Serial.print("WiFi Power Save: ");
  Serial.println(wifiPowerSaveConfigured ? "BAT THANH CONG" : "BAT THAT BAI");
  Serial.print("Power mode: ");
  Serial.println(wifiPowerSaveModeName());
  Serial.println("PIR/FSM/MQTT: VAN HOAT DONG LIEN TUC");
  Serial.println("==================================");

  // Hien trong giai doan khoi dong; updateDisplay() se tra LCD ve man hinh dem.
  lcd.setCursor(0, 2); lcd.print("PowerSave: MODEM   ");
  lcd.setCursor(0, 3);
  lcd.print(wifiPowerSaveConfigured ? "Trang thai: DA BAT   " : "Trang thai: LOI      ");
}

// Chuyen sang trang thai FSM moi va luu moc thoi gian de tinh timeout
void setFsmState(FsmState nextState) {
  fsmState = nextState;
  fsmChangedAt = millis();
  Serial.print("FSM -> ");
  Serial.println(fsmName());
}

// Dieu khien servo dong (0 do) hoac mo (90 do) barie va yeu cau gui trang thai ngay
void setGate(bool open) {
  if (gate_open == open) return;
  gate_open = open;
  gateServo.write(open ? GATE_OPEN_ANGLE : GATE_CLOSED_ANGLE);
  // Trang thai barie chi co the ton tai rat ngan trong mot chuoi PIR.
  // Yeu cau publish ngay o cuoi loop de dashboard khong bo lo khoanh khac MO.
  publishStateRequested = true;
  Serial.print("BARIE -> ");
  Serial.println(open ? "MO" : "DONG");
}

// Bat coi bip ngan khong chan vong lap (mac dinh 200 ms)
void startBeep(unsigned long durationMs = 200, unsigned int frequency = 1200) {
  buzzerMode = BUZZER_BEEP;
  tone(BUZZER_PIN, frequency);
  buzzerNextAt = millis() + durationMs;
}

// Bat coi hu bao dong nhieu nhip khi cua hang day/tu choi hoac qua tai
void startAlarm() {
  buzzerMode = BUZZER_ALARM;
  alarmStep = 0;
  tone(BUZZER_PIN, ALARM_FREQUENCY[alarmStep]);
  buzzerNextAt = millis() + ALARM_DURATION[alarmStep];
}

// Tat coi ngay lap tuc va dua ve trang thai nghi
void stopBuzzer() {
  noTone(BUZZER_PIN);
  buzzerMode = BUZZER_IDLE;
}

// Cap nhat trang thai coi theo millis() de khong dung delay() gay treo mach
void updateBuzzer() {
  if (buzzerMode == BUZZER_IDLE || (long)(millis() - buzzerNextAt) < 0) return;

  if (buzzerMode == BUZZER_BEEP) {
    stopBuzzer();
    return;
  }

  alarmStep++;
  if (alarmStep >= ALARM_STEP_COUNT) {
    stopBuzzer();
    return;
  }

  if (ALARM_FREQUENCY[alarmStep] == 0) noTone(BUZZER_PIN);
  else tone(BUZZER_PIN, ALARM_FREQUENCY[alarmStep]);
  buzzerNextAt = millis() + ALARM_DURATION[alarmStep];
}

// Doc muc tin hieu tho tu chan cam bien PIR (HIGH la dang phat hien chuyen dong)
bool readSensorActive(uint8_t pin) {
  return digitalRead(pin) == SENSOR_ACTIVE_LEVEL;
}

// Loc nhieu (debounce): tin hieu phai giu on dinh du 40 ms moi cong nhan doi trang thai
bool updateSensor(DebouncedSensor& sensor) {
  bool rawNow = readSensorActive(sensor.pin);
  unsigned long now = millis();

  if (rawNow != sensor.rawActive) {
    sensor.rawActive = rawNow;
    sensor.rawChangedAt = now;
  }

  if (sensor.active != sensor.rawActive && now - sensor.rawChangedAt >= SENSOR_DEBOUNCE_MS) {
    sensor.active = sensor.rawActive;
    return true;
  }
  return false;
}

// Hop nhat trang thai PIR A that va PIR A ao (khi mo phong tu Dashboard)
bool effectiveSensorA() {
  return sensorA.active || virtualSensorA;
}

// Hop nhat trang thai PIR B that va PIR B ao (khi mo phong tu Dashboard)
bool effectiveSensorB() {
  return sensorB.active || virtualSensorB;
}

// Gui goi JSON telemetry day du (co co retained) len topic .../store/data
void publishAll() {
  if (!client.connected()) return;

  JsonDocument doc;
  doc["current"] = current_people;
  doc["in"] = total_in;
  doc["out"] = total_out;
  doc["denied"] = denied_entries;
  doc["max"] = MAX_PEOPLE;
  doc["status"] = capacityStatus();
  doc["sensor_a"] = effectiveSensorA();
  doc["sensor_b"] = effectiveSensorB();
  doc["fsm"] = fsmName();
  doc["gate_open"] = gate_open;
  doc["gate_angle"] = gate_open ? GATE_OPEN_ANGLE : GATE_CLOSED_ANGLE;
  doc["power_save"] = wifiPowerSaveConfigured;
  doc["power_mode"] = wifiPowerSaveModeName();
  doc["uptime_ms"] = millis();

  char buffer[384];
  serializeJson(doc, buffer);
  // Retain telemetry de dashboard mo sau van nhan ngay trang thai moi nhat.
  if (client.publish(TOPIC_DATA, buffer, true)) {
    publishStateRequested = false;
  } else if (millis() - lastTelemetryPublishErrorAt >= 2000) {
    lastTelemetryPublishErrorAt = millis();
    Serial.print("MQTT LOI: Khong publish duoc telemetry, payload bytes=");
    Serial.print(strlen(buffer));
    Serial.print(", buffer bytes=");
    Serial.println(MQTT_BUFFER_SIZE);
  }
}

// Gui su kien roi rac (IN / OUT / DENIED) len topic .../store/event
void publishPersonEvent(const char* direction) {
  if (!client.connected()) return;

  JsonDocument doc;
  doc["direction"] = direction;
  doc["current"] = current_people;
  doc["in"] = total_in;
  doc["out"] = total_out;
  doc["denied"] = denied_entries;
  doc["max"] = MAX_PEOPLE;
  doc["status"] = capacityStatus();
  doc["gate_open"] = gate_open;
  doc["uptime_ms"] = millis();

  char buffer[256];
  serializeJson(doc, buffer);
  client.publish(TOPIC_EVENT, buffer);
}

// Gui phan hoi thanh cong/that bai cua lenh dieu khien len .../store/command/response
void publishCommandResponse(const char* command, bool success, const char* message) {
  if (!client.connected()) return;

  JsonDocument doc;
  doc["command"] = command;
  doc["success"] = success;
  doc["message"] = message;
  doc["uptime_ms"] = millis();

  char buffer[256];
  serializeJson(doc, buffer);
  client.publish(TOPIC_COMMAND_RESPONSE, buffer);
}

enum PowerBenchmarkState {
  POWER_BENCHMARK_IDLE,
  POWER_BENCHMARK_NO_SAVE,
  POWER_BENCHMARK_MIN_MODEM
};

struct PowerBenchmarkMetrics {
  uint32_t loopSamples;
  uint64_t totalLoopIntervalUs;
  uint32_t maxLoopIntervalUs;
  uint32_t wifiDropSamples;
  uint32_t mqttDropSamples;
  uint32_t minFreeHeap;
  int32_t lastRssi;
};

PowerBenchmarkState powerBenchmarkState = POWER_BENCHMARK_IDLE;
PowerBenchmarkMetrics activePowerMetrics = {};
PowerBenchmarkMetrics noSaveMetrics = {};
PowerBenchmarkMetrics minModemMetrics = {};
unsigned long powerBenchmarkPhaseStartedAt = 0;
unsigned long powerBenchmarkLastLoopUs = 0;
unsigned long powerBenchmarkLastRssiAt = 0;

// Tinh thoi gian trung binh moi vong loop (don vi micro-giay) cho bai do benchmark
uint32_t averageLoopIntervalUs(const PowerBenchmarkMetrics& metrics) {
  if (metrics.loopSamples == 0) return 0;
  return metrics.totalLoopIntervalUs / metrics.loopSamples;
}

// Dat lai bo dem chi so truoc khi bat dau mot pha do Power Save
void resetPowerBenchmarkMetrics() {
  activePowerMetrics = {};
  activePowerMetrics.minFreeHeap = ESP.getFreeHeap();
  activePowerMetrics.lastRssi = WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0;
  powerBenchmarkPhaseStartedAt = millis();
  powerBenchmarkLastLoopUs = 0;
  powerBenchmarkLastRssiAt = millis();
}

// In ket qua do Power Save (loop, heap, RSSI, so mau mat mang) ra Serial Monitor
void printPowerBenchmarkMetrics(const char* label, const PowerBenchmarkMetrics& metrics) {
  Serial.print("Che do: "); Serial.println(label);
  Serial.print("  So mau loop: "); Serial.println(metrics.loopSamples);
  Serial.print("  Loop interval trung binh (us): "); Serial.println(averageLoopIntervalUs(metrics));
  Serial.print("  Loop interval lon nhat (us): "); Serial.println(metrics.maxLoopIntervalUs);
  Serial.print("  Heap nho nhat (byte): "); Serial.println(metrics.minFreeHeap);
  Serial.print("  RSSI cuoi pha (dBm): "); Serial.println(metrics.lastRssi);
  Serial.print("  Mau mat WiFi: "); Serial.println(metrics.wifiDropSamples);
  Serial.print("  Mau mat MQTT: "); Serial.println(metrics.mqttDropSamples);
}

// Gui ket qua so sanh truoc/sau Power Save len topic .../store/benchmark
void publishPowerBenchmarkResult() {
  if (!client.connected()) return;

  JsonDocument doc;
  doc["duration_ms_each"] = POWER_BENCHMARK_PHASE_MS;
  doc["before_mode"] = "WIFI_PS_NONE";
  doc["before_avg_loop_us"] = averageLoopIntervalUs(noSaveMetrics);
  doc["before_max_loop_us"] = noSaveMetrics.maxLoopIntervalUs;
  doc["before_min_heap"] = noSaveMetrics.minFreeHeap;
  doc["before_rssi"] = noSaveMetrics.lastRssi;
  doc["before_wifi_drop_samples"] = noSaveMetrics.wifiDropSamples;
  doc["before_mqtt_drop_samples"] = noSaveMetrics.mqttDropSamples;
  doc["after_mode"] = "WIFI_PS_MIN_MODEM";
  doc["after_avg_loop_us"] = averageLoopIntervalUs(minModemMetrics);
  doc["after_max_loop_us"] = minModemMetrics.maxLoopIntervalUs;
  doc["after_min_heap"] = minModemMetrics.minFreeHeap;
  doc["after_rssi"] = minModemMetrics.lastRssi;
  doc["after_wifi_drop_samples"] = minModemMetrics.wifiDropSamples;
  doc["after_mqtt_drop_samples"] = minModemMetrics.mqttDropSamples;
  doc["power_measurement"] = "not_available_in_wokwi";

  char buffer[640];
  serializeJson(doc, buffer);
  client.publish(TOPIC_BENCHMARK, buffer, true);
}

// Bat dau bai do A/B Power Save: 8s tat Modem-sleep -> 8s bat Modem-sleep
bool startPowerBenchmark() {
  if (powerBenchmarkState != POWER_BENCHMARK_IDLE || !client.connected()) return false;

  if (!WiFi.setSleep(WIFI_PS_NONE)) {
    Serial.println("BENCHMARK LOI: Khong the tat WiFi Modem-sleep.");
    return false;
  }

  wifiPowerSaveConfigured = false;
  powerBenchmarkState = POWER_BENCHMARK_NO_SAVE;
  resetPowerBenchmarkMetrics();
  Serial.println("\n========== POWER-SAVE A/B BENCHMARK ==========");
  Serial.println("PHA 1/2: WIFI_PS_NONE (khong power-save), 8 giay");
  Serial.println("PIR/FSM/MQTT van chay; benchmark khong chan loop.");
  return true;
}

// Cap nhat chi so benchmark trong tung vong loop (khong chan PIR/FSM/MQTT)
void updatePowerBenchmark() {
  if (powerBenchmarkState == POWER_BENCHMARK_IDLE) return;

  unsigned long nowUs = micros();
  if (powerBenchmarkLastLoopUs != 0) {
    uint32_t intervalUs = nowUs - powerBenchmarkLastLoopUs;
    activePowerMetrics.loopSamples++;
    activePowerMetrics.totalLoopIntervalUs += intervalUs;
    if (intervalUs > activePowerMetrics.maxLoopIntervalUs) {
      activePowerMetrics.maxLoopIntervalUs = intervalUs;
    }
  }
  powerBenchmarkLastLoopUs = nowUs;

  if (WiFi.status() != WL_CONNECTED) activePowerMetrics.wifiDropSamples++;
  if (!client.connected()) activePowerMetrics.mqttDropSamples++;
  uint32_t freeHeap = ESP.getFreeHeap();
  if (freeHeap < activePowerMetrics.minFreeHeap) activePowerMetrics.minFreeHeap = freeHeap;

  unsigned long now = millis();
  if (now - powerBenchmarkLastRssiAt >= 500) {
    powerBenchmarkLastRssiAt = now;
    if (WiFi.status() == WL_CONNECTED) activePowerMetrics.lastRssi = WiFi.RSSI();
  }
  if (now - powerBenchmarkPhaseStartedAt < POWER_BENCHMARK_PHASE_MS) return;

  if (powerBenchmarkState == POWER_BENCHMARK_NO_SAVE) {
    noSaveMetrics = activePowerMetrics;
    Serial.println("\n--- KET QUA TRUOC KHI BAT POWER-SAVE ---");
    printPowerBenchmarkMetrics("WIFI_PS_NONE", noSaveMetrics);

    if (!WiFi.setSleep(WIFI_PS_MIN_MODEM)) {
      Serial.println("BENCHMARK LOI: Khong the bat WIFI_PS_MIN_MODEM.");
      powerBenchmarkState = POWER_BENCHMARK_IDLE;
      configureWifiPowerSave();
      return;
    }

    wifiPowerSaveConfigured = true;
    powerBenchmarkState = POWER_BENCHMARK_MIN_MODEM;
    resetPowerBenchmarkMetrics();
    Serial.println("\nPHA 2/2: WIFI_PS_MIN_MODEM (power-save), 8 giay");
    return;
  }

  minModemMetrics = activePowerMetrics;
  powerBenchmarkState = POWER_BENCHMARK_IDLE;
  Serial.println("\n--- KET QUA SAU KHI BAT POWER-SAVE ---");
  printPowerBenchmarkMetrics("WIFI_PS_MIN_MODEM", minModemMetrics);
  Serial.println("\n--- SO SANH ---");
  Serial.print("Loop avg truoc/sau (us): ");
  Serial.print(averageLoopIntervalUs(noSaveMetrics)); Serial.print(" / ");
  Serial.println(averageLoopIntervalUs(minModemMetrics));
  Serial.print("MQTT drop truoc/sau: ");
  Serial.print(noSaveMetrics.mqttDropSamples); Serial.print(" / ");
  Serial.println(minModemMetrics.mqttDropSamples);
  Serial.println("Dong dien (mA): Wokwi khong mo phong, khong the do truc tiep.");
  Serial.println("Che do cuoi: WIFI_PS_MIN_MODEM (DA KHOI PHUC)");
  Serial.println("==============================================\n");

  publishPowerBenchmarkResult();
  publishAll();
  publishCommandResponse("benchmark_power_save", true, "Benchmark hoan tat; xem Wokwi Terminal va topic benchmark");
}

// Huy chuoi mo phong PIR ao dang chay (dung khi nhan lenh reset)
void cancelRemoteDemo() {
  remoteDemoMode = REMOTE_DEMO_NONE;
  remoteDemoStage = 0;
  virtualSensorA = false;
  virtualSensorB = false;
}

// Khoi tao chuoi kich hoat PIR ao tu xa (simulate_in / out / timeout) de chay qua dung FSM that
bool startRemoteDemo(RemoteDemoMode mode) {
  if (remoteDemoMode != REMOTE_DEMO_NONE || fsmState != IDLE ||
      sensorA.active || sensorB.active) {
    Serial.println("MO PHONG TU XA BI TU CHOI: He thong dang ban.");
    if (client.connected()) client.publish(TOPIC_ALERT, "SIMULATION_BUSY: Hay cho chuoi hien tai ket thuc.");
    return false;
  }

  if (mode == REMOTE_DEMO_OUT && current_people == 0) {
    Serial.println("MO PHONG RA BI TU CHOI: Cua hang dang rong.");
    if (client.connected()) client.publish(TOPIC_ALERT, "SIMULATION_OUT_IGNORED: So nguoi hien tai bang 0.");
    return false;
  }

  remoteDemoMode = mode;
  remoteDemoStage = 0;
  virtualSensorA = mode == REMOTE_DEMO_IN || mode == REMOTE_DEMO_A_ONLY;
  virtualSensorB = mode == REMOTE_DEMO_OUT || mode == REMOTE_DEMO_B_ONLY;
  remoteDemoNextAt = millis() + (mode == REMOTE_DEMO_A_ONLY || mode == REMOTE_DEMO_B_ONLY ? 500 : 650);

  if (mode == REMOTE_DEMO_IN) Serial.println("MQTT DEMO: Bat dau chuoi A -> B");
  else if (mode == REMOTE_DEMO_OUT) Serial.println("MQTT DEMO: Bat dau chuoi B -> A");
  else if (mode == REMOTE_DEMO_A_ONLY) Serial.println("MQTT TEST: Chi kich hoat PIR A de kiem tra timeout");
  else Serial.println("MQTT TEST: Chi kich hoat PIR B de kiem tra timeout");
  publishAll();
  return true;
}

// Chuyen pha tin hieu PIR ao theo thoi gian: A -> A&B -> B -> tat (giong nguoi di qua cua)
bool updateRemoteDemo() {
  if (remoteDemoMode == REMOTE_DEMO_NONE ||
      (long)(millis() - remoteDemoNextAt) < 0) return false;

  if (remoteDemoMode == REMOTE_DEMO_A_ONLY || remoteDemoMode == REMOTE_DEMO_B_ONLY) {
    virtualSensorA = false;
    virtualSensorB = false;
    remoteDemoMode = REMOTE_DEMO_NONE;
    return true;
  }

  remoteDemoStage++;
  if (remoteDemoStage == 1) {
    // Nguoi dang di qua giua hai PIR: ca hai cung HIGH trong thoi gian ngan.
    virtualSensorA = true;
    virtualSensorB = true;
    remoteDemoNextAt = millis() + 350;
  } else if (remoteDemoStage == 2) {
    // Cam bien dau tien nha, cam bien thu hai van con nhan chuyen dong.
    virtualSensorA = remoteDemoMode == REMOTE_DEMO_OUT;
    virtualSensorB = remoteDemoMode == REMOTE_DEMO_IN;
    remoteDemoNextAt = millis() + 650;
  } else {
    virtualSensorA = false;
    virtualSensorB = false;
    remoteDemoMode = REMOTE_DEMO_NONE;
  }
  return true;
}

// Nhan lenh MQTT tu topic .../store/command, kiem tra JSON + token roi thuc thi lenh
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];

  Serial.print("MQTT nhan: [");
  Serial.print(topic);
  Serial.print("] ");
  Serial.println(message);

  if (String(topic) != TOPIC_COMMAND) return;

  // Lenh dieu khien phai la JSON co token. Day la lop phan quyen co ban
  // cho mo phong tren public broker, khong thay the bao mat production.
  JsonDocument commandDoc;
  DeserializationError commandError = deserializeJson(commandDoc, message);
  if (commandError) {
    Serial.println("TU CHOI: Command khong phai JSON hop le.");
    client.publish(TOPIC_ALERT, "UNAUTHORIZED_COMMAND: Dinh dang command khong hop le.");
    publishCommandResponse("unknown", false, "Command khong phai JSON hop le");
    return;
  }

  const char* receivedToken = commandDoc["token"] | "";
  const char* receivedCommand = commandDoc["command"] | "";
  if (String(receivedToken) != COMMAND_TOKEN) {
    Serial.println("TU CHOI: Sai command token.");
    client.publish(TOPIC_ALERT, "UNAUTHORIZED_COMMAND: Sai token dieu khien.");
    publishCommandResponse(receivedCommand, false, "Sai token dieu khien");
    return;
  }

  message = String(receivedCommand);
  Serial.print("Command da xac thuc: ");
  Serial.println(message);

  if (message == "reset") {
    cancelRemoteDemo();
    current_people = 0;
    total_in = 0;
    total_out = 0;
    denied_entries = 0;
    setGate(false);
    setFsmState(IDLE);
    updateLCDFlag = true;
    startBeep(120);
    publishAll();
    publishCommandResponse("reset", true, "Da dat lai bo dem");
  } else if (message.startsWith("set_max:")) {
    int newMax = message.substring(8).toInt();
    if (newMax > 0 && newMax <= 100) {
      MAX_PEOPLE = newMax;
      updateLCDFlag = true;
      startBeep(120);
      publishAll();
      publishCommandResponse(receivedCommand, true, "Da cap nhat MAX");
    } else {
      publishCommandResponse(receivedCommand, false, "MAX phai nam trong khoang 1..100");
    }
  } else if (message == "buzzer_on") {
    startBeep(500, 1500);
    publishCommandResponse("buzzer_on", true, "Da bat coi thu");
  } else if (message == "buzzer_off") {
    stopBuzzer();
    publishCommandResponse("buzzer_off", true, "Da tat coi");
  } else if (message == "get_status") {
    publishAll();
    publishCommandResponse("get_status", true, "Da publish trang thai");
  } else if (message == "benchmark_power_save") {
    bool started = startPowerBenchmark();
    publishCommandResponse("benchmark_power_save", started,
      started ? "Da bat dau benchmark 8s NONE + 8s MIN_MODEM" : "Khong the bat dau benchmark luc nay");
  } else if (message == "simulate_in") {
    bool started = startRemoteDemo(REMOTE_DEMO_IN);
    publishCommandResponse("simulate_in", started, started ? "Da bat dau mo phong A -> B" : "Khong the bat dau mo phong luc nay");
  } else if (message == "simulate_out") {
    bool started = startRemoteDemo(REMOTE_DEMO_OUT);
    publishCommandResponse("simulate_out", started, started ? "Da bat dau mo phong B -> A" : "Cua hang rong hoac he thong dang ban");
  } else if (message == "simulate_timeout_a") {
    bool started = startRemoteDemo(REMOTE_DEMO_A_ONLY);
    publishCommandResponse("simulate_timeout_a", started, started ? "Da bat dau kiem thu timeout A" : "He thong dang ban");
  } else if (message == "simulate_timeout_b") {
    bool started = startRemoteDemo(REMOTE_DEMO_B_ONLY);
    publishCommandResponse("simulate_timeout_b", started, started ? "Da bat dau kiem thu timeout B" : "He thong dang ban");
  } else if (message == "test_mqtt_reconnect") {
    reconnectTestPending = true;
    publishCommandResponse("test_mqtt_reconnect", true, "Dang kiem tra MQTT reconnect");
    client.publish(TOPIC_ALERT, "RECONNECT_TEST: ESP32 chu dong ngat MQTT de kiem tra tu ket noi lai.");
    client.disconnect();
    lastMqttAttempt = millis() - MQTT_RETRY_MS;
  } else {
    publishCommandResponse(receivedCommand, false, "Command khong duoc ho tro");
  }
}

// Ket noi Wi-Fi lan dau khi khoi dong (cho toi da 15 giay)
void beginWifi() {
  Serial.print("Ket noi WiFi");
  WiFi.begin(ssid, password);
  unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startedAt < 15000) {
    delay(250);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nWiFi OK, IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("WiFi Power Save dang ap dung: ");
    Serial.println(wifiPowerSaveModeName());
  } else {
    Serial.println("\nWiFi chua san sang, se thu lai trong loop().");
  }
}

// Tu dong ket noi lai Wi-Fi moi 10 giay neu mat mang (khong chan loop)
void ensureWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  unsigned long now = millis();
  if (now - lastWifiAttempt < WIFI_RETRY_MS) return;
  lastWifiAttempt = now;
  WiFi.disconnect();
  WiFi.begin(ssid, password);
}

// Tu ket noi lai MQTT moi 5 giay, dang ky LWT 'offline' va subscribe kenh command
void ensureMqtt() {
  if (WiFi.status() != WL_CONNECTED || client.connected()) return;
  unsigned long now = millis();
  if (now - lastMqttAttempt < MQTT_RETRY_MS) return;
  lastMqttAttempt = now;

  String clientId = "ESP32-Nhom25-" + String(random(0xffff), HEX);
  Serial.print("Ket noi MQTT...");
  if (client.connect(clientId.c_str(), TOPIC_DEVICE_STATUS, 0, true, "offline")) {
    Serial.println("Thanh cong");
    client.subscribe(TOPIC_COMMAND);
    client.publish(TOPIC_DEVICE_STATUS, "online", true);
    publishAll();
    if (reconnectTestPending) {
      client.publish(TOPIC_ALERT, "RECONNECT_TEST_OK: ESP32 da ket noi lai MQTT va tiep tuc publish.");
      reconnectTestPending = false;
    }
  } else {
    Serial.print("Loi rc=");
    Serial.println(client.state());
  }
}

// Cap nhat noi dung 4 dong tren LCD2004 va bat/tat LED xanh-do theo suc chua
void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Khach vao: "); lcd.print(total_in);
  lcd.setCursor(0, 1); lcd.print("Khach ra:  "); lcd.print(total_out);
  lcd.setCursor(0, 2); lcd.print("Hien tai:  "); lcd.print(current_people);
  lcd.setCursor(14, 2); lcd.print("/"); lcd.print(MAX_PEOPLE);
  lcd.setCursor(0, 3);

  if (current_people > MAX_PEOPLE) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    lcd.print("TT: QUA TAI!");
  } else if (current_people == MAX_PEOPLE) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    lcd.print("DAY - TU CHOI:");
    lcd.print(denied_entries);
  } else {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
    lcd.print("TT: AN TOAN");
  }
}

// Xu ly khi xac nhan luot khach VAO (A -> B): tang bo dem, bat coi, gui event IN
void handleIn() {
  total_in++;
  current_people++;
  updateLCDFlag = true;

  Serial.println("SU KIEN: A -> B, CO NGUOI DI VAO");
  if (current_people > MAX_PEOPLE) {
    startAlarm();
    if (client.connected()) client.publish(TOPIC_ALERT, "QUA TAI: So nguoi da vuot gioi han!");
  } else {
    startBeep(220, 1500);
  }

  publishPersonEvent("IN");
  publishAll();
}

// Xu ly TU CHOI luot vao khi cua hang da day: giu barie dong, tang denied, hu coi
void handleDeniedEntry() {
  denied_entries++;
  updateLCDFlag = true;
  setGate(false);
  startAlarm();

  Serial.println("TU CHOI: Cua hang da day, barie giu dong.");
  if (client.connected()) {
    client.publish(TOPIC_ALERT, "ENTRY_DENIED: Cua hang da day, khong cho vao!");
  }
  publishPersonEvent("DENIED");
  publishAll();
}

// Xu ly khi xac nhan luot khach RA (B -> A): chan so am, giam current, gui event OUT
void handleOut() {
  if (current_people == 0) {
    Serial.println("BO QUA: Nhan su kien RA khi cua hang dang rong.");
    return;
  }

  total_out++;
  current_people--;
  updateLCDFlag = true;
  startBeep(220, 950);
  Serial.println("SU KIEN: B -> A, CO NGUOI DI RA");
  publishPersonEvent("OUT");
  publishAll();
}

// May trang thai 7 buoc (FSM): phan biet huong A->B / B->A, timeout 8s, chong ket 6s
void processDirection(bool a, bool b) {
  unsigned long elapsed = millis() - fsmChangedAt;

  switch (fsmState) {
    case IDLE:
      if (a && b) setFsmState(BOTH_BLOCKED);
      else if (a) {
        if (current_people >= MAX_PEOPLE) {
          handleDeniedEntry();
          setFsmState(ENTRY_DENIED);
        } else {
          setGate(true);
          setFsmState(A_FIRST);
        }
      } else if (b) {
        if (current_people > 0) {
          setGate(true);
          setFsmState(B_FIRST);
        } else {
          Serial.println("BO QUA: PIR B kich hoat khi cua hang dang rong, barie giu dong.");
          if (client.connected()) client.publish(TOPIC_ALERT, "EMPTY_EXIT_IGNORED: Khong mo barie khi current bang 0.");
          setFsmState(BOTH_BLOCKED);
        }
      }
      break;

    case A_FIRST:
      if (b) {
        handleIn();
        setFsmState(IN_CONFIRMED);
      } else if (elapsed > SEQUENCE_TIMEOUT_MS) {
        Serial.println("TIMEOUT A: Khong du chuoi A -> B, khong dem.");
        setGate(false);
        setFsmState(a ? BOTH_BLOCKED : IDLE);
      }
      break;

    case B_FIRST:
      if (a) {
        handleOut();
        setFsmState(OUT_CONFIRMED);
      } else if (elapsed > SEQUENCE_TIMEOUT_MS) {
        Serial.println("TIMEOUT B: Khong du chuoi B -> A, khong dem.");
        setGate(false);
        setFsmState(b ? BOTH_BLOCKED : IDLE);
      }
      break;

    case IN_CONFIRMED:
    case OUT_CONFIRMED:
    case ENTRY_DENIED:
    case BOTH_BLOCKED:
      if (!a && !b) {
        setGate(false);
        setFsmState(IDLE);
      }
      else if (elapsed > CLEAR_TIMEOUT_MS) {
        Serial.println("RESET FSM: Cam bien bi giu qua lau.");
        setGate(false);
        // Neu PIR van HIGH thi cho no nha het, tranh dem hoac tu choi lap lai.
        setFsmState((a || b) ? BOTH_BLOCKED : IDLE);
      }
      break;
  }
}

// Khoi tao phan cung (LCD, GPIO, Servo), bat Power Save Wi-Fi va cau hinh MQTT
void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();

  pinMode(PIR_A_PIN, INPUT);
  pinMode(PIR_B_PIN, INPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  gateServo.setPeriodHertz(50);
  gateServo.attach(SERVO_PIN, 500, 2400);
  gateServo.write(GATE_CLOSED_ANGLE);
  gate_open = false;

  sensorA.rawActive = sensorA.active = readSensorActive(sensorA.pin);
  sensorB.rawActive = sensorB.active = readSensorActive(sensorB.pin);
  sensorA.rawChangedAt = sensorB.rawChangedAt = millis();
  fsmChangedAt = millis();

  lcd.clear();
  lcd.setCursor(1, 0); lcd.print("NHOM 25 - DE TAI 52");
  lcd.setCursor(1, 1); lcd.print("DEM KHACH A <-> B");

  configureWifiPowerSave();
  beginWifi();
  client.setServer(mqtt_server, 1883);
  if (client.setBufferSize(MQTT_BUFFER_SIZE)) {
    Serial.print("MQTT buffer: ");
    Serial.print(MQTT_BUFFER_SIZE);
    Serial.println(" bytes");
  } else {
    Serial.println("MQTT LOI: Khong cap phat duoc buffer 768 bytes.");
  }
  client.setCallback(mqttCallback);
  updateDisplay();
}

// Vong lap chinh khong chan: duy tri mang, cap nhat coi/PIR/FSM, LCD va gui telemetry 2s
void loop() {
  ensureWifi();
  ensureMqtt();
  if (client.connected()) client.loop();

  updateBuzzer();
  bool remoteDemoChanged = updateRemoteDemo();

  bool sensorAChanged = updateSensor(sensorA);
  bool sensorBChanged = updateSensor(sensorB);
  processDirection(effectiveSensorA(), effectiveSensorB());

  if (sensorAChanged || sensorBChanged || remoteDemoChanged || publishStateRequested) publishAll();

  if (updateLCDFlag) {
    updateDisplay();
    updateLCDFlag = false;
  }

  unsigned long now = millis();
  if (now - lastPublish >= PUBLISH_INTERVAL_MS) {
    lastPublish = now;
    publishAll();
  }

  updatePowerBenchmark();

  delay(10);
}
