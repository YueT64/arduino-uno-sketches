// Arduino Uno R3 + DHT11 + 串口蓝牙模块
// 手机控制 D13，Uno 每两秒向手机发送温度和湿度。
// 在库管理器安装 Blinker。DHT.h、DHT.cpp 与本文件放在同一个文件夹。
// 上传前先断电并断开 D0、D1 上的蓝牙信号线，详细接线见 README.md。

// 先选择低功耗蓝牙模式，再引入 Blinker 库。
#define BLINKER_BLE
#include <Blinker.h>
#include "DHT.h"

// 手机组件的键名要和下面四个字符串一致
BlinkerButton lightButton("btn-abc");
BlinkerNumber temperatureBox("num-tem");
BlinkerNumber humidityBox("num-hum");
BlinkerNumber counterBox("num-abc");

DHT dht(4, DHT11);         // 传感器数据线接 D4
unsigned long lastRead = 0; // 上一次读数时的毫秒数
unsigned long count = 0;    // 收到的有效按键命令数，复位后清零
bool lightOn = false;       // 开机时灯灭

// 手机开关控制 D13，普通点动按键也可以切换灯
void controlLight(const String &state) {
  // on 开灯，off 关灯，tap 将原来的亮灭状态反过来。其他消息忽略。
  if (state == "on") lightOn = true;
  else if (state == "off") lightOn = false;
  else if (state == "tap") lightOn = !lightOn;
  else return;

  digitalWrite(13, lightOn);
  // 把灯的状态发回手机。问号表达式表示灯亮就发 on，灯灭就发 off。
  lightButton.print(lightOn ? "on" : "off");
  count++;
  counterBox.print(count);
}

void setup() {
  pinMode(13, OUTPUT);  // LED1 由手机控制
  pinMode(12, OUTPUT);  // LED2 用来提示读取失败
  digitalWrite(13, LOW);
  digitalWrite(12, LOW);
  dht.begin();
  // Uno 的 D0 接收，D1 发送。上传程序时先断开蓝牙串口线。
  Blinker.begin(0, 1, 9600);
  // 绑定按键，收到 btn-abc 的消息时 Blinker 会自动调用 controlLight。
  lightButton.attach(controlLight);
}

void loop() {
  Blinker.run();  // 持续接收手机指令

  // millis() 记录开机后经过的毫秒数。还没到两秒就结束本轮 loop，
  // 下一轮会马上再次运行 Blinker.run()，不用停下来等两秒。
  if (millis() - lastRead < 2000) return;
  lastRead = millis();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  // isnan 检查读数是否无效。失败时不上传，手机可能仍显示上一次的值。
  if (isnan(temperature) || isnan(humidity)) {
    digitalWrite(12, HIGH);  // 红灯常亮提示传感器读取失败
    return;
  }
  digitalWrite(12, LOW);
  // 分别更新手机的 num-tem 和 num-hum 两个数值组件。
  temperatureBox.print(temperature);
  humidityBox.print(humidity);
}
