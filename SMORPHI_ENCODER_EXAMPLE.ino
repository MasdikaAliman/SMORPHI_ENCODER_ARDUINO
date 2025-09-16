#define ENCODER_A 25   // Channel A
#define ENCODER_B 23   // Channel B

volatile long encoderCount = 0;

void IRAM_ATTR handleEncoderA() {
  // baca arah dengan channel B
  if (digitalRead(ENCODER_A) == digitalRead(ENCODER_B)) {
    encoderCount++;  // searah jarum jam
  } else {
    encoderCount--;  // berlawanan jarum jam
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ENCODER_A, INPUT_PULLUP);
  pinMode(ENCODER_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_A), handleEncoderA, CHANGE);
}

void loop() {
  static long lastCount = 0;
  if (encoderCount != lastCount) {
    Serial.println(encoderCount);
    lastCount = encoderCount;
  }
}
