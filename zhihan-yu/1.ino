
#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>

PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.setClock(100000);

  Serial.println("正在初始化 PN532...");

  nfc.begin();

  uint32_t version = nfc.getFirmwareVersion();

  if (!version) {
    Serial.println("PN532 初始化失败！");
    while (1);
  }

  nfc.SAMConfig();

  Serial.println("PN532 初始化成功！");
  Serial.println("请放置 NFC 卡片...");
}

void loop() {
  uint8_t uid[7];
  uint8_t uidLength;

  bool success = nfc.readPassiveTargetID(
    PN532_MIFARE_ISO14443A,
    uid,
    &uidLength,
    500
  );

  if (success) {
    Serial.print("检测到卡片 UID: ");

    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10) Serial.print("0");
      Serial.print(uid[i], HEX);
      Serial.print(" ");
    }

    Serial.println();
    delay(1000);
  }
}