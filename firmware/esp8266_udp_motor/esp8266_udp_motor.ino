# ESP8266 Firmware

```cpp
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

// ================= WiFi CONFIG =================
const char* ssid = "Vikram";
const char* password = "12345678";

// ================= UDP CONFIG ==================
WiFiUDP udp;
unsigned int localPort = 4210;
char packetBuffer[10];

// ================= PIN MAPPING =================
// Enable pin (PWM)
#define EN  D4    // Motor enable (PWM)

// Motor direction pins
#define IN1 D0    // Left motor IN1
#define IN2 D1    // Left motor IN2
#define IN3 D3    // Right motor IN3
#define IN4 D2    // Right motor IN4

// ================= MOTOR SPEED =================
const int MOTOR_SPEED = 255;   // 0–255 (PWM)

// ================= SAFETY ======================
unsigned long lastCommandTime = 0;
const unsigned long COMMAND_TIMEOUT = 300; // ms

// ================= MOTOR FUNCTIONS =============

void stopRobot() {
  analogWrite(EN, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  analogWrite(EN, MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(EN, MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void moveBackward() {
  analogWrite(EN, MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  analogWrite(EN, MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// ================= SETUP =======================
void setup() {
  Serial.begin(115200);

  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();

  Serial.println("\n🔌 Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi connected");
  Serial.print("📡 ESP IP Address: ");
  Serial.println(WiFi.localIP());

  udp.begin(localPort);
  Serial.println("📥 UDP listening on port 4210");
}

// ================= LOOP ========================
void loop() {
  int packetSize = udp.parsePacket();

  if (packetSize) {
    int len = udp.read(packetBuffer, 10);
    if (len > 0) packetBuffer[len] = '\0';

    char cmd = packetBuffer[0];
    lastCommandTime = millis();

    Serial.print("➡️ Command received: ");
    Serial.println(cmd);

    switch (cmd) {
      case 'F':
        moveForward();
        break;

      case 'B':
        moveBackward();
        break;

      case 'L':
        turnLeft();
        break;

      case 'R':
        turnRight();
        break;

      case 'S':
      default:
        stopRobot();
        break;
    }
  }

  // ========== SAFETY WATCHDOG ==========
  if (millis() - lastCommandTime > COMMAND_TIMEOUT) {
    stopRobot();
  }
}
```
