
int Button = 2;
int LED = 13;
boolean onoff = LOW;
boolean lastButton = HIGH;

int Button_1 = 3;
int LED_1 = 12;
boolean onoff_1 = LOW;
boolean lastButton_1 = HIGH;

void setup() {
  pinMode(Button, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(Button_1, INPUT);
  pinMode(LED_1, OUTPUT);
  digitalWrite(LED, LOW);
  digitalWrite(LED_1, LOW);
}

void loop() {
  boolean buttonNow = digitalRead(Button);
  boolean buttonNow_1 = digitalRead(Button_1);

  // 任意一个按键的状态变了，就等 20 毫秒再确认。
  if (buttonNow != lastButton || buttonNow_1 != lastButton_1) {
    delay(20);

    // D3 按键控制 D13。
    if (buttonNow != lastButton && digitalRead(Button) == buttonNow) {
      lastButton = buttonNow;
      if (buttonNow == LOW) {
        onoff = !onoff;
        digitalWrite(LED, onoff);
      }
    }

    // D2 按键控制 D12。
    if (buttonNow_1 != lastButton_1 &&
        digitalRead(Button_1) == buttonNow_1) {
      lastButton_1 = buttonNow_1;
      if (buttonNow_1 == LOW) {
        onoff_1 = !onoff_1;
        digitalWrite(LED_1, onoff_1);
      }
    }
  }
}

