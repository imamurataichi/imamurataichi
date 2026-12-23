/**
 * @file led.h
 * @brief LEDの制御モジュール(ヘッダー)
 * @author Yuji KATSUTA, Makoto TANABE
 */

#pragma once //1度だけインクルードするように設定
typedef struct {
    volatile unsigned char pattern; //LEDの点灯パターンを格納する変数
    int period; //LEDの点滅周期を格納する変数
    int mode; //LEDの動作モードを格納する変数
}ledv; //'ledv'と構造体で定義

typedef ledv *ledvp; //構造体へのポインタ型'ledvp'を定義

/**
 * @brief LED点灯関数
 * @param [in] n 2進表示する数値
 * @details
 * 詳細説明
 * - LED点灯関数
 * - bit4が使用できないので、
 * - bit4を除いた7bitで2進数表示
 */

//関数宣言
ledvp lv(void);
void ledout(int n);
void led(int n);
void ledblinkmode(int mode);
void ledblinktime(int msec);
void init_led(void);
void led_handler(void);
#define LED_MAX_PERIOD 2147483547
