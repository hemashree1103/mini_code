#include <WiFi.h>
#include <esp_now.h>

#include <OneWire.h>
#include <DallasTemperature.h>

#define FSR_PIN 34
#define ONE_WIRE_BUS 15

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

//==================================================
typedef struct struct_message
{
  char irStatus[20];

} struct_message;

struct_message incomingData;

//==================================================
void OnDataRecv(const esp_now_recv_info *info,
                const uint8_t *incomingDataBytes,
                int len)
{
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));

  sensors.requestTemperatures();

  float tempC = sensors.getTempCByIndex(0);
  float tempF = tempC * 9.0 / 5.0 + 32.0;

  int fsrRaw = analogRead(FSR_PIN);

  float voltage = fsrRaw * (3.3 / 4095.0);

  String fsrStatus;

  if (fsrRaw < 300)
    fsrStatus = "No Pressure";
  else if (fsrRaw < 1200)
    fsrStatus = "Low Pressure";
  else if (fsrRaw < 2800)
    fsrStatus = "Medium Pressure";
  else
    fsrStatus = "High Pressure";

  Serial.println();
  Serial.println("=======================================");
  Serial.println(" DATA RECEIVED FROM TRANSMITTER");
  Serial.println("=======================================");

  Serial.print("IR Sensor Status : ");
  Serial.println(incomingData.irStatus);

  Serial.println("---------------------------------------");

  Serial.print("Temperature : ");
  Serial.print(tempC);
  Serial.println(" C");

  Serial.print("Temperature : ");
  Serial.print(tempF);
  Serial.println(" F");

  Serial.println("---------------------------------------");

  Serial.print("FSR Raw Value : ");
  Serial.println(fsrRaw);

  Serial.print("Voltage : ");
  Serial.print(voltage);
  Serial.println(" V");

  Serial.print("Pressure Status : ");
  Serial.println(fsrStatus);

  Serial.println("=======================================");
  Serial.println();
}

//==================================================
void setup()
{
  Serial.begin(115200);

  pinMode(FSR_PIN, INPUT);

  sensors.begin();

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK)
  {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("==================================");
  Serial.println(" ESP32 RECEIVER READY");
  Serial.println(" Waiting for IR Data...");
  Serial.println("==================================");
}

//==================================================
void loop()
{
}