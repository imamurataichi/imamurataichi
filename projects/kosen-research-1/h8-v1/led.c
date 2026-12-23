#include "led.h"
#include "timer.h"
#include "hardware_init.h"
// timer_get_timerv0() を利用するために必要

// マイコンのレジスタ定義ヘッダ（V0の環境に合わせてインクルードしてください）
// 例: #include <h8/reg3067.h> 

// 内部変数としてLEDパラメータを保持（仕様書に基づく初期値: pattern=0x05, period=1000, mode=1）
static ledv _ledValue = {0x05, 1000, 1};

// LEDパラメータへのポインタを返す
ledvp lv(void) {
    return &_ledValue;
}

// ハードウェア（H8マイコンのPBポート）へ直接出力する関数
void ledout(int n) {
    static int oled = -1; // 前回の出力を記憶
    if (oled != n) {
        oled = n;
        // PBポートへの出力（bit4以外を反転して出力するロジック）
        // ※ 実際のポートレジスタ名（PBDRなど）は環境に合わせてください
        PBDR = ~n | 0x10; 
    }
}

// 点灯パターンを設定する（出力はしない）
void led(int n) {
    _ledValue.pattern = n;
}

// 点滅モードを設定する
void ledblinkmode(int mode) {
    _ledValue.mode = mode;
}

// 点滅周期を設定する
void ledblinktime(int msec) {
    _ledValue.period = msec;
}

// 点灯・点滅の判断と実行を行う（メインループ内で定期的に呼ばれる）
void ledexec(void) {
    // タイマー0のカウント値を取得
    int count = timer_get_timerv0()->count;
    int period = _ledValue.period;
    int mode = _ledValue.mode;
    
    int blink_phase = 0;
    int is_on = 0; // 0:消灯, 1:点灯

    switch (mode) {
        case 0:
            // モード0: 常時点灯
            is_on = 1;
            break;
        case 1:
            // モード1: 点滅周期を切り捨てで近似
            blink_phase = count / (period / MIN_BLINK_PERIOD_MS);
            if (blink_phase % 2 == 0) is_on = 1;
            break;
        case 2:
            // モード2: 点滅周期を四捨五入して近似
            blink_phase = count / ((period + MIN_BLINK_PERIOD_MS / 2) / MIN_BLINK_PERIOD_MS);
            if (blink_phase % 2 == 0) is_on = 1;
            break;
        case 3:
            // モード3: 長期的に正確な周期になるように判断
            blink_phase = count * MIN_BLINK_PERIOD_MS / period;
            if (blink_phase % 2 == 0) is_on = 1;
            break;
        default:
            is_on = 1;
            break;
    }

    // 判定結果に基づいて点灯または消灯を実行
    if (is_on) {
        ledout(_ledValue.pattern);
    } else {
        ledout(0);
    }
}
