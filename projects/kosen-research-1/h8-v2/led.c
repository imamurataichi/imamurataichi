/**
 * @file led.c
 * @brief LEDの制御モジュール
 * @author Yuji KATSUTA, Makoto TANABE
 */
#include "led.h"
#include"timer.h"

#ifndef H8_H
#define H8_H
#include <stdlib.h>
#include <h8/reg3067.h>
#include <mes2.h>
#endif /* H8_H */


static ledv settings;
static int last_output, first, on, elapsed, interval;

ledvp lv(void) { return &settings; }

void init_led(void)
{
    last_output=-1;
    first=1;
    on=elapsed=0;
    settings.pattern=5;
    settings.mode=1;
    ledblinktime(1000);
}

void ledout(int n)
{
    n &= 0xef;
    if (last_output==n) return;
    PBDR = (~n) & 0xff;
    last_output=n;
}

/* タイマ0の比較一致割込みだけを一時的に禁止し、元の設定に戻す。 */
void led(int n)
{
    unsigned char saved=TCR0_8;
    TCR0_8=saved & ~0x40;
    settings.pattern=(unsigned char)n;
    TCR0_8=saved;
}

/* モードと周期の変更はタイマ停止中のみ。 */
void ledblinktime(int ms)
{
    settings.period=ms;
    interval=0;
    if (ms<200 || ms>LED_MAX_PERIOD) return;
    if (settings.mode==1) interval=ms/200;
    if (settings.mode==2) interval=(ms+100)/200;
}

void ledblinkmode(int mode)
{
    settings.mode=mode;
    ledblinktime(settings.period);
}

/* 100 msごとに1回。待ち合わせも標準出力も行わない。 */
void led_handler(void)
{
    int mode=settings.mode, b=settings.period;
    if (mode<0 || mode>3 || b<=0 || b>LED_MAX_PERIOD ||
        (mode && b<200)) {
        ledout(0);
        return;
    }
    if (first) {
        first=0;
        on=1;
    } else if (mode==3) {
        /* 端数を次回に繰り越し、加算時のオーバーフローを避ける。 */
        if (elapsed>=b-200) {
            elapsed-=b-200;
            on=!on;
        } else elapsed+=200;
    } else if (mode==0) {
        on=1;
    } else if (++elapsed>=interval) {
        elapsed=0;
        on=!on;
    }
    ledout(on ? settings.pattern : 0);
}
