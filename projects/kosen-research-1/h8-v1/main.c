#include <stdio.h>
#include "led.h"
#include "timer.h"
#include "motor.h"
#include "nled.h"
#include "hardware_init.h"
#include "getint.h"

int main(int argc, char **argv) {
    // 1. 変数の宣言とデフォルト値の設定 (仕様 V1)
    int motor_on = 0;
    int motor_rotation_count = 0;
    int current_encoder_state, previous_encoder_state;
    
    int led_pattern = 0x05;      // -N: 点灯パターン (初期値 0x05)
    int led_blink_period = 1000; // -B: 点滅周期 (初期値 1000ms)
    int led_blink_mode = 1;      // -F: 点滅モード (初期値 1)
    int debug_mode = 0;          // -DEBUG1

    // 2. 実行時オプションの読み取り (getintを使用)
    getint(argc, argv, "-N", &led_pattern);
    getint(argc, argv, "-B", &led_blink_period);
    getint(argc, argv, "-F", &led_blink_mode);
    getint(argc, argv, "-DEBUG", &debug_mode);

    // 3. 設定値の表示 (Usage)
    printf("Blink Period: %d msec, Mode: %d, Pattern: 0x%02x\n", 
            led_blink_period, led_blink_mode, led_pattern);

    // 4. ハードウェアとタイマーの初期化
    hardware_init();
    init_timer0(COUNT_100MSEC, NULL); // 100ms周期のタイマー
    start_timer0();

    // 5. LEDモジュールの初期設定
    ledblinkmode(led_blink_mode);
    ledblinktime(led_blink_period);
    led(led_pattern);

    previous_encoder_state = motor_encoder_state();

    // 6. メインループ
    while (1) {
        // スタート(P51)とストップ(P50)の同時押しで終了
        if (((P5DR >> 1) & 1) == 0 && (P5DR & 1) == 0) break;

        // モード切替
        if ((P5DR & 1) == 0) motor_on = 1;      // P51: ON
        if (((P5DR >> 1) & 1) == 0) motor_on = 0; // P50: OFF

        // モータ制御
        if (motor_on) {
            if (((P5DR >> 3) & 1) == 0) motor_fwd(); // P53=0: 正転
            else motor_rev();                        // P53=1: 逆転
        } else {
            motor_stop();
        }

        // エンコーダによる回転数カウント (V0の構文ミスを修正)
        current_encoder_state = motor_encoder_state();
        if (previous_encoder_state != current_encoder_state) {
            if (previous_encoder_state == 3 && current_encoder_state == 1) {
                motor_rotation_count = (motor_rotation_count + 1) % 10000;
            } else if (previous_encoder_state == 3 && current_encoder_state == 2) {
                motor_rotation_count = (motor_rotation_count + 9999) % 10000;
            }
            previous_encoder_state = current_encoder_state;
        }

        // 数値LED表示
        number_led(motor_rotation_count);

        // LED点灯・点滅の実行 (V1の核心)
        ledexec();

        // デバッグ出力
        if (debug_mode) {
            printf("Count: %d, Timer: %d\r", 
                   motor_rotation_count, timer_get_timerv0()->count);
        }
    }

    // 7. 終了処理
    stop_timer0();
    motor_stop();
    ledout(0); // LED消灯
    number_led_off();
    printf("\nProgram Stopped.\n");

    return 0;
}