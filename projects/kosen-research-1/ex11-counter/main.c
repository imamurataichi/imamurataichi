#include <stdio.h>
#include"counter.h"

int main(void)
{
    printf("初期値は%dです。\n",getcount());
    countup();
    countup();
    printf("現在のカウンター値は%dです。\n",getcount());
    
    resetcount();
    printf("リセット後のカウンター値は%dです。\n",getcount());

    countup();
    printf("再カウント後のカウンター値は%dです。\n",getcount());
    return 0;
}
