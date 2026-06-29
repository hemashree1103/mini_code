#include <WiFi.h>
#include <esp_now.h>

// ------------------------------
// IR Sensor Pin
// ------------------------------
#define IR_PIN 4

// Replace with your receiver ESP32 MAC address
uint8_t receiverMAC[] = {0x24, 0x6F, 0x28, 0x12, 0x34, 0x56};

// Data structure
typedef struct struct_message {
  char irStatus[20];
} struct_message;

struct_message data;

// Callback after sending
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  if (status == ESP_NOW_SEND_SUCCESS)
    Serial.println("Success");
  else
    Serial.println("Failed");
}

void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add receiver");
    return;
  }

  Serial.println("ESP-NOW Transmitter Ready");
}

void loop() {

  int irValue = digitalRead(IR_PIN);

  if (irValue == LOW)
    strcpy(data.irStatus, "OBJECT_DETECTED");
  else
    strcpy(data.irStatus, "NO_OBJECT");

  esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));

  Serial.print("IR Status: ");
  Serial.println(data.irStatus);

  delay(1000);
}