
// 检查 OLED 常用的两个地址，串口显示找到的地址
/*void startOLED() {
  Wire.begin();
  Wire.setWireTimeout(25000, true);
  for (int address = 0x3C; address <= 0x3D; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("OLED address: 0x");
      Serial.println(address, HEX);
      oled.setI2CAddress(address * 2);  // U8x8 使用左移一位的地址
      oled.begin();
      oled.setFont(u8x8_font_chroma48medium8_r);
      oled.clearDisplay();
      return;
    }
  }
  Serial.println("OLED not found. Check SDA and SCL.");
  while (true) delay(1000);  // 检查接线后按 RESET
}

void setup() {
  Serial.begin(9600);
  startOLED();
  oled.drawString(3, 1, "Student ID");
  oled.drawString(5, 3, "2026531146");  // 在这里修改学号
}

void loop() {
  // 屏幕会保留数字，无需反复刷新
}*/
#include <Wire.h>
#include <U8x8lib.h>

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);

void setup() {
  oled.setI2CAddress(0x3C * 2);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);

  oled.drawString(3, 1, "Student ID");
  oled.drawString(3, 3, "2026531146");
}

void loop() {
}
