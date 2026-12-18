#include <stdbool.h>
#include <stm8s.h>
#include "main.h"
#include "milis.h"
#include "daughterboard.h"
//#include "delay.h"
//#include "uart1.h"
//#include <stdio.h>


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);      // taktovani MCU na 16MHz
    init_milis();
    //init_uart1();
    GPIO_Init(L1_PORT,L1_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(L2_PORT,L2_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(L3_PORT, L3_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(S_SW_PORT, S_SW_PIN, GPIO_MODE_IN_PU_NO_IT);
    GPIO_Init(S_PLUS_PORT, S_PLUS_PIN, GPIO_MODE_IN_PU_NO_IT);
    GPIO_Init(S_MINUS_PORT, S_MINUS_PIN, GPIO_MODE_IN_PU_NO_IT);
}


int main(void)
{   bool zmacks1 = false;
    bool zmackplus = false;
    bool zmackminus = false;
    int ledka = 0;
    uint32_t time1 = 0;
    uint32_t time2 = 0;
    uint32_t time3 = 0;  
    uint32_t timeswitches = 0;        
    uint16_t l1_period = 300;
    uint16_t l2_period = 500;
    uint16_t l3_period = 700;
    uint16_t * led_pointer = & l1_period;
    
    init();

    while (1) {
        if ((milis() - time1 > l1_period ) && ledka == 0) {
            REVERSE(L1);
            time1 = milis();
            //printf("%ld\n", time);
        
        }
        if ((milis() - time2 > l2_period) && ledka == 1 ) {
            REVERSE(L2);
            time2 = milis();
            //printf("%ld\n", time);
        
        }
                
        if ((milis() - time3 > l3_period) && ledka == 2 ) {
            REVERSE(L3);
            time3 = milis();
            //printf("%ld\n", time);
        
        }
        if (milis()-timeswitches > 30) {
            if (PUSH(S_SW) && ! zmacks1){
                if (ledka == 0){
                    if (READ(L1) == true){
                        REVERSE(L1);
                    }
                    ledka = ledka + 1;
                    led_pointer = & l1_period;

                }
                else if (ledka == 1) {
                    if (READ(L2) == true){
                        REVERSE(L2);
                    }
                    ledka = ledka + 1;
                    led_pointer = & l2_period;
                }
                else {
                    if (READ(L3) == true){
                        REVERSE(L3);
                    }
                    ledka = 0;
                    led_pointer = & l3_period;
                }
            }
            if (PUSH(S_PLUS) && ! zmackplus){
                *led_pointer -= 50;
            }
            if (PUSH(S_MINUS) && ! zmackminus){
                *led_pointer += 50;
            }


            timeswitches = milis();
            zmacks1 = PUSH(S_SW);
            zmackplus = PUSH(S_PLUS);
            zmackminus = PUSH(S_MINUS);

        }
        
        //delay_ms(333);
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
