/*
 * Дверца клетки: ИК-пульт (NEC) -> серво SG90        ВЕРСИЯ 3
 * Arduino Uno, IRremote 4.x, Servo
 *
 * Кнопка 0 (0x16) -> 0 градусов  (закрыто)
 * Кнопка 1 (0x0C) -> 90 градусов (открыто)
 *
 * Проверка без пульта: в Serial Monitor отправьте 0 или 1.
 * Всё, что видит приёмник, пишется в монитор (в том числе помехи).
 */
#define DECODE_NEC            // наш пульт
#define DECODE_HASH           // чтобы помехи тоже были видны в мониторе
#include <IRremote.hpp>       // #define должны стоять ДО этой строки
#include <Servo.h>
#include <EEPROM.h>

const uint8_t SERVO_PIN = 9;
const uint8_t IR_PIN    = 11;

const uint8_t CMD_CLOSE = 0x16;
const uint8_t CMD_OPEN  = 0x0C;

const uint8_t CLOSED_ANGLE = 0;    // если серво гудит у упора, поставьте 10
const uint8_t OPEN_ANGLE   = 90;

const uint8_t  STEP_MS     = 10;   // 1 градус за STEP_MS мс (меньше = быстрее)
const uint16_t HOLD_MS     = 600;  // через столько после хода серво отключается
const int      EEPROM_ADDR = 0;    // здесь хранится последнее положение

Servo door;
uint8_t currentAngle = CLOSED_ANGLE;
uint8_t targetAngle  = CLOSED_ANGLE;
unsigned long lastStepMs = 0;

void moveTo(uint8_t angle) {
  targetAngle = angle;
  if (!door.attached()) {
    door.write(currentAngle);      // включаемся с того положения, где стоим
    door.attach(SERVO_PIN);
  }
  lastStepMs = millis();
  EEPROM.update(EEPROM_ADDR, angle);
}

void stopServo() {
  door.detach();
  digitalWrite(SERVO_PIN, LOW);    // без этого D9 иногда зависает в HIGH
}

void runCommand(uint8_t cmd) {
  if (cmd == CMD_CLOSE) {
    Serial.println(F("CLOSE"));
    moveTo(CLOSED_ANGLE);
  } else if (cmd == CMD_OPEN) {
    Serial.println(F("OPEN"));
    moveTo(OPEN_ANGLE);
  }
}

void readRemote() {
  if (!IrReceiver.decode()) return;

  decode_type_t protocol = IrReceiver.decodedIRData.protocol;
  uint16_t address = IrReceiver.decodedIRData.address;
  uint16_t cmd     = IrReceiver.decodedIRData.command;
  bool isRepeat    = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;

  IrReceiver.resume();             // сразу освобождаем приёмник

  if (protocol != NEC) {           // помеха или испорченная посылка
    Serial.println(F("noise"));
    return;
  }
  if (isRepeat) return;            // кнопку держат

  if (address == 0x00 && (cmd == CMD_CLOSE || cmd == CMD_OPEN)) {
    runCommand(cmd);
  } else {
    Serial.print(F("other button: address 0x"));
    Serial.print(address, HEX);
    Serial.print(F(" command 0x"));
    Serial.println(cmd, HEX);
  }
}

void readSerial() {                // управление из монитора, без пульта
  int c = Serial.read();
  if (c == '0') runCommand(CMD_CLOSE);
  if (c == '1') runCommand(CMD_OPEN);
}

void updateServo() {
  if (!door.attached()) return;

  if (currentAngle != targetAngle) {
    if (millis() - lastStepMs >= STEP_MS) {
      lastStepMs = millis();
      if (targetAngle > currentAngle) currentAngle++;
      else                            currentAngle--;
      door.write(currentAngle);
    }
  } else if (millis() - lastStepMs >= HOLD_MS) {
    stopServo();                   // нет жужжания и лишних помех
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(SERVO_PIN, OUTPUT);
  digitalWrite(SERVO_PIN, LOW);

  uint8_t saved = EEPROM.read(EEPROM_ADDR);
  if (saved == CLOSED_ANGLE || saved == OPEN_ANGLE) {
    currentAngle = saved;
    moveTo(saved);                 // держим положение, которое было до перезагрузки
  }

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  Serial.println(F("Ready v3"));
}

void loop() {
  readRemote();
  readSerial();
  updateServo();
}
