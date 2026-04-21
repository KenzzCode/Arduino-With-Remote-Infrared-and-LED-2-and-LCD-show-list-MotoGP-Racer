#include <Arduino.h>
#include <IRremote.hpp>
#include <LiquidCrystal_I2C.h>

const int RECV_PIN = 2;

#define CMD_KEY_1 0x30
#define CMD_KEY_2 0x18

LiquidCrystal_I2C lcd(0x27, 16, 2);

// data pembalap
String tim[] = {
  "Ducati Lenovo",
  "Repsol Honda",
  "Yamaha",
  "KTM Racing",
  "Aprilia Racing"
};

String pembalap[] = {
  "Bagnaia",
  "Marquez",
  "Quartararo",
  "Binder",
  "Espargaro"
};

int indexData = 0;
const int totalData = 5;

void tampilData() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(tim[indexData]);
  lcd.setCursor(0, 1);
  lcd.print(pembalap[indexData]);
}

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  lcd.init();
  lcd.backlight();

  tampilData();
}

void loop() {
  if (IrReceiver.decode()) {

    if (IrReceiver.decodedIRData.command == CMD_KEY_1) {
      indexData++;
      if (indexData >= totalData) indexData = 0;
      tampilData();
    }

    else if (IrReceiver.decodedIRData.command == CMD_KEY_2) {
      indexData--;
      if (indexData < 0) indexData = totalData - 1;
      tampilData();
    }

    IrReceiver.resume();
  }
}