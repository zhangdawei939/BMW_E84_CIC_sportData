/* Feed lines: G ms rawDecimal, S ms speedX10, W ms rawHex */
#include <assert.h>
#define SPORT_INPUT_TEST 1
#include "../cfw_sport_v3/app_e84_sport_v3.c"
int main(void) {
    telemetry_snapshot_t snap = {0};
    passive_reset();
    for (unsigned i=0; i<256; ++i) {
        passive_data.raw=i;
        passive_data.gear_ms=UINT32_MAX-50;
        assert(gear_fresh(100)==((i>=1 && i<=3)||(i>=5 && i<=12)));
        assert(!gear_fresh(200));
    }
    wheel_window w={0};
    char type, data[48];
    unsigned ms, gears=0, wheels=0, assists=0;
    while (scanf(" %c %u %47s",&type,&ms,data)==3) {
        unsigned v;
        if(type=='G'){
            assert(sscanf(data,"%u",&v)==1);
            passive_data.raw=v;
            passive_data.gear_ms=ms;
            snap.gear_valid=false;
            overlay_gear(&snap,ms);
            assert(snap.gear_valid && snap.gear_mode==(v==1?GEAR_N:v==2?GEAR_R:v==3?GEAR_P:GEAR_D));
            assert(snap.gear_num==(v>4?v-4:0));
            gears++;
        }else if(type=='S'){
            assert(sscanf(data,"%u",&v)==1);
            g_target_spd=v;
            g_live.speed_updated_ms=ms;
            g_live.speed_valid=true;
        }else{
            uint8_t b[20];
            assert(type=='W' && strlen(data)==40);
            for(int i=0;i<20;i++){assert(sscanf(data+i*2,"%2x",&v)==1);b[i]=v;}
            passive_data.wheel_x10=wheel_sample(&w,b);
            passive_data.wheel_ms=ms;
            int speed=display_speed(ms);
            if(speed!=g_target_spd) ++assists;
            if(g_target_spd<50) assert(speed==g_target_spd);
            assert(display_speed(ms+301)==g_target_spd);
#ifndef __QNXNTO__
            printf("%u %d %d %d\n",ms,g_target_spd,speed,passive_data.wheel_x10);
#endif
            wheels++;
        }
    }
    printf("SPORT_REPLAY gear samples=%u wheel samples=%u adjusted=%u\n",gears,wheels,assists);
    assert(assists && gears && wheels);
    return 0;
}
