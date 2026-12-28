#include <Servo.h>

Servo myServo;

const int TRIG_PIN = 2;
const int ECHO_PIN = 3;
const int SERVO_PIN = 9;

const float SETPOINT_CM   = 20.0f;    // Titik tengah baru (20 cm dari sensor)
const float MIN_DIST_CM   = 3.0f;     // Batas aman dekat sensor

const float SERVO_LOW_DEG  = 180.0f;  // Kanan -5 deg (rendah)
const float SERVO_HIGH_DEG = 30.0f;   // Kanan +10 deg (tinggi)

const int MIN_US = 600;
const int MAX_US = 2400;

float filteredServoDeg = 105.0f;
const float ALPHA = 0.35f;

int degToUs(float deg) {
  deg = constrain(deg, 0.0f, 180.0f);
  return round(MIN_US + (deg / 180.0f) * (MAX_US - MIN_US));
}

float readCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long dur = pulseIn(ECHO_PIN, HIGH, 25000);
  if (dur == 0) return -1.0f;
  return (dur * 0.0343f) / 2.0f;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  myServo.attach(SERVO_PIN, MIN_US, MAX_US);
  myServo.writeMicroseconds(degToUs((SERVO_LOW_DEG + SERVO_HIGH_DEG) * 0.5f));
  delay(500);
}

void loop() {
  float cm = readCm();
  float targetDeg;

  if (cm < 0.0f || cm > SETPOINT_CM) {
    // Tidak terdeteksi atau bola > 20 cm (di kanan) -> naikkan sisi kanan (30 deg)
    targetDeg = SERVO_HIGH_DEG;
  } else if (cm <= MIN_DIST_CM) {
    // Terlalu dekat ke sensor -> turunkan sisi kanan (180 deg)
    targetDeg = SERVO_LOW_DEG;
  } else {
    // 3 cm -> 180 deg, 20 cm -> 30 deg
    float ratio = (cm - MIN_DIST_CM) / (SETPOINT_CM - MIN_DIST_CM);
    targetDeg = SERVO_LOW_DEG + ratio * (SERVO_HIGH_DEG - SERVO_LOW_DEG);
  }

  filteredServoDeg = (ALPHA * targetDeg) + ((1.0f - ALPHA) * filteredServoDeg);
  myServo.writeMicroseconds(degToUs(filteredServoDeg));

  Serial.print("cm: ");
  Serial.print(cm, 1);
  Serial.print(" | targetDeg: ");
  Serial.print(targetDeg, 1);
  Serial.print(" | outDeg: ");
  Serial.println(filteredServoDeg, 1);

  delay(25);
}
