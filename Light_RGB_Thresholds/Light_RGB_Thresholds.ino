const int red = 9;
const int green = 10;
const int blue = 11;
const int lightPin = A1;

void setup() {
  Serial.begin(9600);

  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
}

void loop() {
  // 读取光敏电阻的模拟信号
  int light = analogRead(lightPin);

  // 串口打印光照读数
  Serial.print("Light: ");
  Serial.println(light);

  if (light > 700) {
    // 熄灭
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);
  }
  else if (light > 500) {
    // 绿色
    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
    digitalWrite(blue, LOW);
  }
  else if (light > 250) {
    // 蓝色
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
    digitalWrite(blue, HIGH);
  }
  else {
    // 红色
    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);
  }

  delay(100);
}
