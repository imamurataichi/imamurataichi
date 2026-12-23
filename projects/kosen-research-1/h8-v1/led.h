#ifndef LED_H
#define LED_H

// タイマーの1カウントあたりの時間(ms)。

#define MIN_BLINK_PERIOD_MS 200

// LEDのパラメータを管理する構造体

typedef struct {
    int pattern; // 点灯パターン
    int period;  // 点滅周期(msec)
    int mode;    // 点滅モード
} ledv;

typedef ledv* ledvp;

// 関数プロトタイプ宣言

ledvp lv(void);
void ledout(int n);
void led(int n);
void ledblinkmode(int mode);
void ledblinktime(int msec);
void ledexec(void);

#endif // LED_H
