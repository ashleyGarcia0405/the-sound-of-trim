#include <Arduino.h>

struct TouchPad {
  const char* name;
  uint8_t pin;
  uint16_t baseline;
  uint16_t raw;
  float intensity;
  bool touched;
  uint16_t threshold;
};

TouchPad pads[] = {
  {"main",  33, 0, 0, 0.0f, false, 25},
  {"boom",  32, 0, 0, 0.0f, false, 25},
  {"mast",  15, 0, 0, 0.0f, false, 25},
  {"hull",  13, 0, 0, 0.0f, false, 18},
  {"stern", 12, 0, 0, 0.0f, false, 18}
};

const int NUM_PADS = sizeof(pads) / sizeof(pads[0]);

int mode = 0; // 0 = Steady Sail, 1 = Heavy Air
bool modeLatch = false;

bool comboMainMast = false;
bool comboMainBoom = false;
bool comboHullStern = false;
bool comboBoomMast = false;

unsigned long lastSend = 0;
const unsigned long SEND_INTERVAL_MS = 40;

uint16_t readTouchAverage(uint8_t pin, int samples = 6) {
  uint32_t sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += touchRead(pin);
    delay(2);
  }
  return sum / samples;
}

float clamp01(float x) {
  if (x < 0.0f) return 0.0f;
  if (x > 1.0f) return 1.0f;
  return x;
}

void calibrateBaselines() {
  Serial.println("CALIBRATING");
  delay(1500);

  for (int i = 0; i < NUM_PADS; i++) {
    uint32_t sum = 0;
    const int N = 25;
    for (int j = 0; j < N; j++) {
      sum += readTouchAverage(pads[i].pin, 4);
      delay(8);
    }
    pads[i].baseline = sum / N;
  }

  Serial.println("BASELINES");
  for (int i = 0; i < NUM_PADS; i++) {
    Serial.print(pads[i].name);
    Serial.print("=");
    Serial.println(pads[i].baseline);
  }
  Serial.println("READY");
}

void updatePads() {
  for (int i = 0; i < NUM_PADS; i++) {
    pads[i].raw = readTouchAverage(pads[i].pin, 4);

    int drop = (int)pads[i].baseline - (int)pads[i].raw;
    if (drop < 0) drop = 0;

    pads[i].touched = (drop >= pads[i].threshold);
    pads[i].intensity = clamp01((float)(drop - pads[i].threshold) / 35.0f);
  }
}

bool touched(const char* name) {
  for (int i = 0; i < NUM_PADS; i++) {
    if (strcmp(pads[i].name, name) == 0) return pads[i].touched;
  }
  return false;
}

float intensityOf(const char* name) {
  for (int i = 0; i < NUM_PADS; i++) {
    if (strcmp(pads[i].name, name) == 0) return pads[i].intensity;
  }
  return 0.0f;
}

void updateCombos() {
  comboMainMast  = touched("main") && touched("mast");
  comboMainBoom  = touched("main") && touched("boom");
  comboHullStern = touched("hull") && touched("stern");
  comboBoomMast  = touched("boom") && touched("mast");
}

void updateMode() {
  bool boomTouched  = touched("boom");
  bool sternTouched = touched("stern");

  if (boomTouched && sternTouched && !modeLatch) {
    mode = 1 - mode;
    modeLatch = true;
  }

  if (!(boomTouched && sternTouched)) {
    modeLatch = false;
  }
}

void sendCSV() {
  // main,boom,mast,hull,stern,mode,cMainMast,cMainBoom,cHullStern,cBoomMast
  Serial.print(intensityOf("main"), 3);  Serial.print(",");
  Serial.print(intensityOf("boom"), 3);  Serial.print(",");
  Serial.print(intensityOf("mast"), 3);  Serial.print(",");
  Serial.print(intensityOf("hull"), 3);  Serial.print(",");
  Serial.print(intensityOf("stern"), 3); Serial.print(",");
  Serial.print(mode);                    Serial.print(",");
  Serial.print(comboMainMast ? 1 : 0);   Serial.print(",");
  Serial.print(comboMainBoom ? 1 : 0);   Serial.print(",");
  Serial.print(comboHullStern ? 1 : 0);  Serial.print(",");
  Serial.println(comboBoomMast ? 1 : 0);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  calibrateBaselines();
}

void loop() {
  updatePads();
  updateCombos();
  updateMode();

  if (millis() - lastSend >= SEND_INTERVAL_MS) {
    lastSend = millis();
    sendCSV();
  }
}