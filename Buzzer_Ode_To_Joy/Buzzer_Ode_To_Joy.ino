const int buzzerPin = 5;

// 音符的频率，单位是 Hz。
const int LOW_SOL = 392;
const int DO = 523;
const int RE = 587;
const int MI = 659;
const int FA = 698;
const int SOL = 784;

// 每行是一句旋律。
const int melody[] = {
  MI, MI, FA, SOL,   SOL, FA, MI, RE,   DO, DO, RE, MI,   MI, RE, RE,
  MI, MI, FA, SOL,   SOL, FA, MI, RE,   DO, DO, RE, MI,   RE, DO, DO,
  RE, RE, MI, DO,   RE, MI, FA, MI, DO,   RE, MI, FA, MI, RE,   DO, RE, LOW_SOL,
  MI, MI, FA, SOL,   SOL, FA, MI, RE,   DO, DO, RE, MI,   RE, DO, DO
};

// 每个数字对应一个音符。2 是一拍，1 是半拍，3 是一拍半，4 是两拍。
const int noteLengths[] = {
  2, 2, 2, 2,   2, 2, 2, 2,   2, 2, 2, 2,   3, 1, 4,
  2, 2, 2, 2,   2, 2, 2, 2,   2, 2, 2, 2,   3, 1, 4,
  2, 2, 2, 2,   2, 1, 1, 2, 2,   2, 1, 1, 2, 2,   2, 2, 4,
  2, 2, 2, 2,   2, 2, 2, 2,   2, 2, 2, 2,   3, 1, 4
};

const int halfBeatMs = 250;
const int noteCount = sizeof(melody) / sizeof(melody[0]);

void setup() {
  pinMode(buzzerPin, OUTPUT);

  for (int i = 0; i < noteCount; i++) {
    unsigned long noteTime = noteLengths[i] * halfBeatMs;
    tone(buzzerPin, melody[i], noteTime * 9 / 10);
    delay(noteTime);  // 每个音末尾留一点空隙。
  }

  noTone(buzzerPin);
}

void loop() {
  // 播放一次后停下。
}
