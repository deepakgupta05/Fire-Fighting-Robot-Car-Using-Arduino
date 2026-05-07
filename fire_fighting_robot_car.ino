#include <Servo.h>

// 🔥 Flame sensor pins
#define FLAME_SENSOR_LEFT A0
#define FLAME_SENSOR_CENTER A1
#define FLAME_SENSOR_RIGHT A2

// 🚗 Motor driver pins
#define MOTOR_L1 5
#define MOTOR_L2 6
#define MOTOR_R1 9
#define MOTOR_R2 10

// 💧 Relay (LOW trigger)
#define RELAY_PIN 7

// 🎯 Servo pin
#define SERVO_PIN 3

Servo waterServo;

// 🔥 Threshold (adjust if needed)
#define FIRE_DETECTED_THRESHOLD 700

// ---------------- SETUP ----------------
void setup() {
    Serial.begin(9600);

    pinMode(MOTOR_L1, OUTPUT);
    pinMode(MOTOR_L2, OUTPUT);
    pinMode(MOTOR_R1, OUTPUT);
    pinMode(MOTOR_R2, OUTPUT);

    pinMode(RELAY_PIN, OUTPUT);

    // ✅ Safe startup state
    digitalWrite(MOTOR_L1, LOW);
    digitalWrite(MOTOR_L2, LOW);
    digitalWrite(MOTOR_R1, LOW);
    digitalWrite(MOTOR_R2, LOW);

    digitalWrite(RELAY_PIN, HIGH); // Pump OFF

    // Servo setup
    waterServo.attach(SERVO_PIN);
    waterServo.write(90);

    pinMode(FLAME_SENSOR_LEFT, INPUT);
    pinMode(FLAME_SENSOR_CENTER, INPUT);
    pinMode(FLAME_SENSOR_RIGHT, INPUT);

    Serial.println("🔥 Robot Ready...");

    delay(2000); // Sensor stabilize
}

// ---------------- LOOP ----------------
void loop() {

    Serial.print("L: "); Serial.print(analogRead(FLAME_SENSOR_LEFT));
    Serial.print(" C: "); Serial.print(analogRead(FLAME_SENSOR_CENTER));
    Serial.print(" R: "); Serial.println(analogRead(FLAME_SENSOR_RIGHT));

    // 🔥 CENTER FIRE
    if (confirmFireCenter()) {
        Serial.println("🔥 Confirmed Fire Center");

        moveForward();
        delay(700);
        stopMotors();

        activateWaterPump();
    }

    // 🔥 LEFT FIRE
    else if (confirmFireLeft()) {
        Serial.println("🔥 Confirmed Fire Left");
        turnLeft();
        deactivateWaterPump();
    }

    // 🔥 RIGHT FIRE
    else if (confirmFireRight()) {
        Serial.println("🔥 Confirmed Fire Right");
        turnRight();
        deactivateWaterPump();
    }

    // ❌ NO FIRE
    else {
        stopMotors();
        deactivateWaterPump();
    }

    delay(200);
}

// ---------------- 🔍 FIRE CONFIRMATION ----------------

bool confirmFireCenter() {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (analogRead(FLAME_SENSOR_CENTER) < FIRE_DETECTED_THRESHOLD) count++;
        delay(50);
    }
    return (count >= 3);
}

bool confirmFireLeft() {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (analogRead(FLAME_SENSOR_LEFT) < FIRE_DETECTED_THRESHOLD) count++;
        delay(50);
    }
    return (count >= 3);
}

bool confirmFireRight() {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (analogRead(FLAME_SENSOR_RIGHT) < FIRE_DETECTED_THRESHOLD) count++;
        delay(50);
    }
    return (count >= 3);
}

// ---------------- 🚗 MOVEMENT ----------------

void moveForward() {
    digitalWrite(MOTOR_L1, HIGH);
    digitalWrite(MOTOR_L2, LOW);
    digitalWrite(MOTOR_R1, HIGH);
    digitalWrite(MOTOR_R2, LOW);
}

void turnLeft() {
    digitalWrite(MOTOR_L1, LOW);
    digitalWrite(MOTOR_L2, HIGH);
    digitalWrite(MOTOR_R1, HIGH);
    digitalWrite(MOTOR_R2, LOW);
}

void turnRight() {
    digitalWrite(MOTOR_L1, HIGH);
    digitalWrite(MOTOR_L2, LOW);
    digitalWrite(MOTOR_R1, LOW);
    digitalWrite(MOTOR_R2, HIGH);
}

void stopMotors() {
    digitalWrite(MOTOR_L1, LOW);
    digitalWrite(MOTOR_L2, LOW);
    digitalWrite(MOTOR_R1, LOW);
    digitalWrite(MOTOR_R2, LOW);
}

// ---------------- 💧 PUMP + SERVO ----------------

void activateWaterPump() {
    Serial.println("🚰 Pump ON");

    digitalWrite(RELAY_PIN, LOW); // ON

    // Servo sweep
    for (int pos = 60; pos <= 120; pos += 5) {
        waterServo.write(pos);
        delay(80);
    }

    for (int pos = 120; pos >= 60; pos -= 5) {
        waterServo.write(pos);
        delay(80);
    }

    delay(1500);

    deactivateWaterPump();
}

void deactivateWaterPump() {
    digitalWrite(RELAY_PIN, HIGH); // OFF
    waterServo.write(90);
}