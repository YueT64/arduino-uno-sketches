const int SW1 = 2;
const int SW2 = 3;
const int buzzer = 5;
// ==================== 低音区 ====================
#define NOTE_C3   131
#define NOTE_CS3  139
#define NOTE_D3   147
#define NOTE_DS3  156
#define NOTE_E3   165
#define NOTE_F3   175
#define NOTE_FS3  185
#define NOTE_G3   196
#define NOTE_GS3  208
#define NOTE_A3   220
#define NOTE_AS3  233
#define NOTE_B3   247

// ==================== 中音区 ====================
#define NOTE_C4   262
#define NOTE_CS4  277
#define NOTE_D4   294
#define NOTE_DS4  311
#define NOTE_E4   330
#define NOTE_F4   349
#define NOTE_FS4  370
#define NOTE_G4   392
#define NOTE_GS4  415
#define NOTE_A4   440
#define NOTE_AS4  466
#define NOTE_B4   494

// ==================== 高音区 ====================
#define NOTE_C5   523
#define NOTE_CS5  554
#define NOTE_D5   587
#define NOTE_DS5  622
#define NOTE_E5   659
#define NOTE_F5   698
#define NOTE_FS5  740
#define NOTE_G5   784
#define NOTE_GS5  831
#define NOTE_A5   880
#define NOTE_AS5  932
#define NOTE_B5   988

// ==================== 降音定义 ====================
// 十二平均律中，升音与对应的降音频率相同
#define NOTE_DB3 NOTE_CS3
#define NOTE_EB3 NOTE_DS3
#define NOTE_GB3 NOTE_FS3
#define NOTE_AB3 NOTE_GS3
#define NOTE_BB3 NOTE_AS3

#define NOTE_DB4 NOTE_CS4
#define NOTE_EB4 NOTE_DS4
#define NOTE_GB4 NOTE_FS4
#define NOTE_AB4 NOTE_GS4
#define NOTE_BB4 NOTE_AS4

#define NOTE_DB5 NOTE_CS5
#define NOTE_EB5 NOTE_DS5
#define NOTE_GB5 NOTE_FS5
#define NOTE_AB5 NOTE_GS5
#define NOTE_BB5 NOTE_AS5

// 休止符
#define REST 0

// ==================== 音阶数组 ====================

// C自然大调
int major[] = {
  NOTE_G3, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4,
  NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_D5
};

// C自然小调
int minor[] = {
  NOTE_G3, NOTE_C4, NOTE_D4, NOTE_EB4, NOTE_F4,
  NOTE_G4, NOTE_AB4, NOTE_BB4, NOTE_C5, NOTE_D5
};

// C和声小调
int harmonicMinor[] = {
  NOTE_G3, NOTE_C4, NOTE_D4, NOTE_EB4, NOTE_F4,
  NOTE_G4, NOTE_AB4, NOTE_B4, NOTE_C5, NOTE_D5
};

// C旋律小调（上行）
int melodicMinor[] = {
  NOTE_G3, NOTE_C4, NOTE_D4, NOTE_EB4, NOTE_F4,
  NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_D5
};

// ==================== 学号 ====================

int student1[] = {2,0,2,6,5,3,1,1,4,6};
int student2[] = {2,0,2,6,5,3,1,0,4,6};
void setup() {
  pinMode(SW1, INPUT);
  pinMode(SW2, INPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // 按下SW1播放学号1
  if (digitalRead(SW1) == LOW) {
    delay(10);

    if (digitalRead(SW1) == LOW) {

      Serial.println("Asian Lick");

      for (int i = 0; i < 10; i++) {
        int number = student1[i];

        tone(buzzer, music[number]);
        delay(300);
        noTone(buzzer);
        delay(100);
      }

      while (digitalRead(SW1) == LOW) {
        delay(1);
      }
    }
  }

  // 按下SW2播放学号2
  if (digitalRead(SW2) == LOW) {
    delay(10);

    if (digitalRead(SW2) == LOW) {

      Serial.println("2026531046");

      for (int i = 0; i < 10; i++) {
        int number = student2[i];

        tone(buzzer, music[number]);
        delay(300);
        noTone(buzzer);
        delay(100);
      }

      while (digitalRead(SW2) == LOW) {
        delay(1);
      }
    }
  }
}