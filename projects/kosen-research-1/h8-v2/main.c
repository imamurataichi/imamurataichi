/**
 * @file h8sample.c
 * @brief h8モーターを回転するプログラム
 * @author Yuji KATSUTA, Makoto TANABE
 * @date 2025.4.23
 */
#include "getint.h"
#include "timer.h"
#include "motor.h"
#include "led.h"
#include "nled.h"
#include "hardware_init.h"


static void usage(const char *name)
{
    printf("usage: %s [-Nzz] [-Fy] [-Bxxx] [-DEBUG1]" LF, name);
    printf("N=0..255 F=0..3 (0 steady, 1..3 blink) B=period(ms)" LF);
}

/* 桁を追加する前に上限を検査する。 */
static int parse_number(const char *s, int hex, int limit)
{
    int base=10, value=0, digit;
    if (hex && s[0]=='0' && (s[1]=='x'||s[1]=='X')) {
        base=16;
        s+=2;
    }
    if (!*s) return -1;
    for (; *s; ++s) {
        if (*s>='0' && *s<='9') digit=*s-'0';
        else if (*s>='a' && *s<='f') digit=*s-'a'+10;
        else if (*s>='A' && *s<='F') digit=*s-'A'+10;
        else return -1;
        if (digit>=base || digit>limit || value>(limit-digit)/base) return -1;
        value=value*base+digit;
    }
    return value;
}

int main(int argc, char **argv)
{
    int current_encoder_state, previous_encoder_state;
    int motor_rotation_count=0, motor_on=0;
    int led_pattern=5, led_blink_period=1000, led_blink_mode=1;
    int debug=0, i;
    for (i=1; i<argc; ++i) {
        const char *p=argv[i];
        if (*p!='-') goto invalid;
        switch (p[1]) {
        case 'N':
            led_pattern=parse_number(p+2,1,255);
            if (led_pattern<0) goto invalid;
            printf("N=%d" LF,led_pattern);
            break;
        case 'F':
            led_blink_mode=parse_number(p+2,0,3);
            if (led_blink_mode<0) goto invalid;
            printf("F=%d" LF,led_blink_mode);
            break;
        case 'B':
            led_blink_period=parse_number(p+2,0,LED_MAX_PERIOD);
            if (led_blink_period<=0) goto invalid;
            printf("B=%d" LF,led_blink_period);
            break;
        case 'D':
            if (p[2]!='E'||p[3]!='B'||p[4]!='U'||p[5]!='G'||p[6]!='1'||p[7]) goto invalid;
            debug=1;
            break;
        default: goto invalid;
        }
    }
    if (led_blink_mode && led_blink_period<200) goto invalid;
    stop_timer0();
    hardware_init();
    init_led();
    motor_stop();
    number_led_off();
    ledout(0);
    ledblinkmode(led_blink_mode);
    ledblinktime(led_blink_period);
    led(led_pattern);
    init_timer0(COUNT_100MSEC, led_handler);
    previous_encoder_state=motor_encoder_state();
    start_timer0();
  while (1)
  {
    if ((P5DR & 3) == 0)  { break; } //スタートとストップ同時押しでbreakする
    if ((P5DR & 1) == 0)  { motor_on = 1; }//モーターON
    if ((P5DR & 2) == 0)  {motor_on = 0; }//モーターOFF
    if (motor_on) {
      if ((P5DR & 8) == 0) {motor_fwd(); }//モータがONかつP5DR & 8のとき、正転する
      else { motor_rev();}//モータがONのとき逆転する
    }
    else { motor_stop();}//モータがOFFのときstopする
    current_encoder_state = motor_encoder_state();
    if ((previous_encoder_state == 3) && (current_encoder_state == 1)) {
      motor_rotation_count++;
      if (motor_rotation_count > 9999) { motor_rotation_count = 0; }
    }
    if ((previous_encoder_state == 3) && (current_encoder_state == 2)){
      motor_rotation_count--;
      if (motor_rotation_count < 0) { motor_rotation_count = 9999; }
    }
    previous_encoder_state = current_encoder_state;
    number_led(motor_rotation_count); //回転数を表示させている。
    if(debug){ //デバッグモードが有効のときはmcount値を標準出力する。
      printf("motor_rotation_count = %d", motor_rotation_count);
      printf(LF);
    }
    led(led_pattern);

  }
  stop_timer0();
  motor_stop();
  ledout(0);
  number_led_off();
  usage(argv[0]);
  return 0;
invalid:
  printf("Invalid option or period" LF);
  usage(argv[0]);
  return 1;
}
