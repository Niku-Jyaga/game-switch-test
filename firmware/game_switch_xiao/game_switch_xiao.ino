// ゲームスイッチ（3ボタン）XIAO ESP32C3 スケッチ
//
// 配線（はんだ無し構成）
//   ボタン1（赤）: NO端子 → D1、COM端子 → GND（青ラインレール）
//   ボタン2（黄）: NO端子 → D2、COM端子 → GND
//   ボタン3（青）: NO端子 → D3、COM端子 → GND
//   ※ NC端子は使わない（絶縁しておく）
//   ※ XIAOはブレッドボード上で90度右回転し、USB-Cをケース側面へ向ける
//
// 動作
//   内蔵プルアップで入力を受け、押下／解放の瞬間だけ
//   USBシリアル（115200bps）へ1行送信する。
//     BTN1_DOWN / BTN1_UP など
//   起動時は READY を送る。
//
// Arduino IDE 設定
//   ボード: XIAO_ESP32C3
//   USB CDC On Boot: Enabled（必須）

const int BUTTON_PINS[3] = {D1, D2, D3};
const unsigned long DEBOUNCE_MS = 25;

bool stableState[3];      // 確定した状態（true=押されている）
bool lastRawState[3];     // 直前の生の読み取り
unsigned long lastChangeMs[3];

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 3; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    stableState[i] = false;
    lastRawState[i] = false;
    lastChangeMs[i] = 0;
  }
  delay(500);
  Serial.println("READY");
}

void loop() {
  unsigned long now = millis();
  for (int i = 0; i < 3; i++) {
    // プルアップ入力なので、押すとLOWになる
    bool pressed = (digitalRead(BUTTON_PINS[i]) == LOW);

    if (pressed != lastRawState[i]) {
      lastRawState[i] = pressed;
      lastChangeMs[i] = now;
    }

    if (pressed != stableState[i] && (now - lastChangeMs[i]) >= DEBOUNCE_MS) {
      stableState[i] = pressed;
      Serial.print("BTN");
      Serial.print(i + 1);
      Serial.println(pressed ? "_DOWN" : "_UP");
    }
  }
}
