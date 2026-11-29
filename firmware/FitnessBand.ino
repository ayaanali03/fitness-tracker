#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Preferences.h>

Adafruit_MPU6050 mpu;
Preferences prefs;

#define SDA_PIN 8
#define SCL_PIN 9

#define STEP_HIGH 1.35
#define STEP_LOW 1.05
#define STEP_DELAY 400

#define SERVICE_UUID        "12345678-1234-1234-1234-123456789000"
#define CHARACTERISTIC_UUID "12345678-1234-1234-1234-123456789001"

BLECharacteristic *dataCharacteristic;

unsigned long lastStepTime = 0;
unsigned long lastUpdate = 0;

unsigned long activeSeconds = 0;
unsigned long inactiveSeconds = 0;

unsigned long workoutSeconds = 0;
unsigned long workoutSteps = 0;

unsigned long steps = 0;
float distance = 0;
int cadence = 0;

bool stepReady = true;
bool workoutActive = false;

float previousMagnitude = 1.0;

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!mpu.begin(0x68)) {
    Serial.println("MPU6050 not found");
    while (1) delay(100);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  prefs.begin("fitness", false);
  steps = prefs.getULong("steps", 0);

  BLEDevice::init("FitnessBand");
  BLEDevice::setMTU(185);

  BLEServer *server = BLEDevice::createServer();

  BLEService *service = server->createService(SERVICE_UUID);

  dataCharacteristic = service->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_NOTIFY
  );

  dataCharacteristic->addDescriptor(new BLE2902());

  service->start();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->start();

  Serial.println("FitnessBand Ready");

  lastUpdate = millis();
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  float x = accel.acceleration.x;
  float y = accel.acceleration.y;
  float z = accel.acceleration.z;

  float magnitude = sqrt(x*x + y*y + z*z) / 9.81;

  unsigned long now = millis();

  if (magnitude > STEP_HIGH && stepReady) {
    if (now - lastStepTime > STEP_DELAY) {
      steps++;
      workoutSteps++;

      lastStepTime = now;
      stepReady = false;

      prefs.putULong("steps", steps);

      Serial.println("Step detected");
    }
  }

  if (magnitude < STEP_LOW) {
    stepReady = true;
  }

  cadence = (now - lastStepTime < 5000)
              ? 60.0 / ((now - lastStepTime) / 1000.0)
              : 0;

  if (cadence > 180) cadence = 180;

  distance = steps * 0.75;

  if (cadence > 0) {
    activeSeconds++;
  } else {
    inactiveSeconds++;
  }

  if (workoutActive) {
    workoutSeconds++;
  }

  if (now - lastUpdate >= 1000) {
    lastUpdate = now;

    String activity = cadence > 0 ? "Walking" : "Idle";

    String json = "{";
    json += "\"steps\":" + String(steps) + ",";
    json += "\"distance_m\":" + String(distance, 2) + ",";
    json += "\"cadence\":" + String(cadence) + ",";
    json += "\"activity\":\"" + activity + "\",";
    json += "\"active_seconds\":" + String(activeSeconds) + ",";
    json += "\"inactive_seconds\":" + String(inactiveSeconds) + ",";
    json += "\"workout_active\":" + String(workoutActive ? "true" : "false") + ",";
    json += "\"workout_steps\":" + String(workoutSteps) + ",";
    json += "\"workout_seconds\":" + String(workoutSeconds);
    json += "}";

    dataCharacteristic->setValue(json.c_str());
    dataCharacteristic->notify();

    Serial.println(json);
  }

  delay(20);
}
