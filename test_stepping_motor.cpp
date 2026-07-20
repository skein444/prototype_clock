/*
  28BYJ-48 (5V) + ULN2003 ドライバボードで
  ステッピングモータを「時計の秒針」のように動かすスケッチ

  ・1秒ごとにハーフステップで進み、60秒でちょうど1回転(4096ステップ)する
  ・端数は整数演算で蓄積して配分するため、長時間動かしてもズレが蓄積しない
  ・実際の時計のように1秒ごとにコツンと進んで止まる「ステップ運針」動作
*/

// ---- ピン設定(ULN2003ドライバボードのIN1〜IN4に接続) ----
const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;

// ---- 28BYJ-48 ハーフステップ駆動シーケンス(8ステップ1周期) ----
const uint8_t STEP_SEQ[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1},
};

// 出力軸1回転あたりのハーフステップ数(内部ギア比 約1/64として)
const long STEPS_PER_REV = 4096;

// 1ステップあたりのウェイト[ms](カクつく/脱調する場合は増やす)
const int STEP_DELAY_MS = 2;

// 運針処理の周期[ms]
const unsigned long TICK_INTERVAL_MS = 1000;

// ---- 内部状態 ----
int stepIndex = 0;         // STEP_SEQのインデックス(0〜7)
long remainder = 0;        // 端数繰り越し用アキュムレータ
unsigned long lastTickMs = 0;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  lastTickMs = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - lastTickMs >= TICK_INTERVAL_MS) {
    lastTickMs += TICK_INTERVAL_MS;  // 基準時刻を加算方式でずらし、ドリフトを防ぐ

    // 60秒でちょうどSTEPS_PER_REV進むよう、整数演算で端数を管理
    remainder += STEPS_PER_REV;
    int stepsNow = remainder / 60;
    remainder -= (long)stepsNow * 60;

    moveSteps(stepsNow);
  }
}

// 指定ステップ数だけハーフステップで進める(正転方向)
void moveSteps(int steps) {
  for (int i = 0; i < steps; i++) {
    stepIndex = (stepIndex + 1) % 8;   // 逆回転させたい場合は (stepIndex + 7) % 8 に変更
    writeStep(stepIndex);
    delay(STEP_DELAY_MS);
  }
  coilsOff();  // 停止中はコイルを消磁して発熱・消費電流を抑える
}

void writeStep(int index) {
  digitalWrite(IN1, STEP_SEQ[index][0]);
  digitalWrite(IN2, STEP_SEQ[index][1]);
  digitalWrite(IN3, STEP_SEQ[index][2]);
  digitalWrite(IN4, STEP_SEQ[index][3]);
}

void coilsOff() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
