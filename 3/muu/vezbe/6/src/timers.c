#include <stdint.h>
#include <at89c51rc2.h>
#include "timers.h"
#include "gpio.h"

// hardversko = bounce
// softversko = debounce

uint8_t gl_reg_cnt = 256-230;
uint16_t gl_soft_cnt;
uint16_t gl_stop_time = 4000 * 10;	  // 10 sekundi
uint16_t cnt;
uint16_t cnt_2s;
uint16_t cnt_10s;
volatile bit tim0_1s;	// govori da ta promenljiva uvek treba dobije poslednju vrednost iz memorije
// nikad ne znamo kad ce biti prekid, pa treba da naglasimo da ne kesira ovo
volatile bit tim1_2s;
// volatile bit tim1_10s; 
volatile bit tim1_250us = 0;
volatile bit tim0_10ms;
volatile uint8_t debounce_cnt_start = 0; 
volatile uint8_t debounce_cnt_program = 0;
volatile uint8_t debounce_cnt_speed = 0;

volatile uint8_t debounced_P0 = 0xFF;
static uint8_t last_raw_P0 = 0xFF;

void initTIM0(uint8_t mod, uint16_t reg_cnt, uint16_t soft_cnt){	// bilo bi 8_t da koristimo osmonitni rezim
	toggleTIM0_IT(0);
	TMOD &= ~(0x03);
	TMOD |= (mod & 0x03);
	gl_reg_cnt = reg_cnt;
	gl_soft_cnt = soft_cnt;

	cnt = 0;
	tim0_1s = 0;
 					 
	resetTIM0();
	toggleTIM0(1);
	toggleTIM0_IT(1);
}

void initTIM1(uint8_t mod, uint8_t reg_cnt, uint16_t soft_cnt){
	toggleTIM1_IT(0);
	TMOD &= ~0xF0;
	TMOD |= (mod & 0x03) << 4;   // mod = 2 for 8-bit auto-reload
	gl_reg_cnt = reg_cnt;
	gl_soft_cnt = soft_cnt;
	cnt_2s = 0;
	cnt_10s = 0;
	tim1_2s = 0;
//	tim1_10s = 0;
 					 
	resetTIM1();
	toggleTIM1(1);
	toggleTIM1_IT(1);
}

void toggleTIM0_IT(uint8_t on_off){
 	EA = (on_off & 0x01);	// omogucavanje prekida
	ET0 = (on_off & 0x01);  // omogucavanje rada tajmera
}

void toggleTIM1_IT(uint8_t on_off){
 	EA = (on_off & 0x01);	// omogucavanje prekida
//	EA = 1;
	ET1 = (on_off & 0x01);  // omogucavanje rada tajmera
}

void resetTIM0(void){
	TH0 = ((gl_reg_cnt>>8) & (0x00FF));		// moze i samo uint8_t(reg_cnt>>8)	
	TL0 = gl_reg_cnt & 0x00FF;
}

void resetTIM1(void){	
	TH1 = gl_reg_cnt;
	TL1 = gl_reg_cnt;
}

void toggleTIM0(uint8_t on_off){
 	TR0 = (on_off & 0x01);
}

void toggleTIM1(uint8_t on_off){
 	TR1 = (on_off & 0x01);
}

void TIM0_IT(void) interrupt 1{		// timer0-1, timer1-3		 
	resetTIM0();
 	
	tim0_10ms = 1;
	++cnt;
	if(cnt>=gl_soft_cnt){
	 	cnt = 0;
		tim0_1s = 1;
	}

	
	TF0 = 0;

}

void TIM1_IT(void) interrupt 3{		// timer0-1, timer1-3	
	//TH1 = gl_reg_cnt;
	//TL1 = gl_reg_cnt;
	 
	// resetTIM1();
 	uint8_t raw;
	raw = get_P0();
	++cnt_2s;
	// ++cnt_10s;
	tim1_250us = 1;
	if(cnt_2s>=gl_soft_cnt){
	 	cnt_2s = 0;
		tim1_2s = 1;
	}
	
	//if(cnt_10s>=gl_stop_time){
	 //	cnt_10s = 0;
	//	tim1_10s = 1;
	//	toggleTIM1(0);
	//}

	debounced_P0 = debouncing(raw, last_raw_P0, debounced_P0, 0x01, &debounce_cnt_start);
    debounced_P0 = debouncing(raw, last_raw_P0, debounced_P0, 0x02, &debounce_cnt_program);
    debounced_P0 = debouncing(raw, last_raw_P0, debounced_P0, 0x04, &debounce_cnt_speed);
    last_raw_P0 = raw;
}

void setTIM1_speed(uint16_t soft_cnt){
    ET1 = 0;          // da ISR ne cita gl_soft_cnt usred upisa
    gl_soft_cnt = soft_cnt;
    cnt_2s = 0;
    tim1_2s = 0;
    ET1 = 1;
}

uint8_t debouncing(uint8_t curr_P0, uint8_t last_P0, uint8_t curr_soft_P0, uint8_t pin, uint8_t *deb_cnt){

	// tasteri su aktivni na nuli
	//if(!(curr_hard_P0_stanje & 0x01) && (last_hard_P0_stanje & 0x01)){ 	// kad se pritisne ide sa 1 na 0, normally closed
	//	 start = ~start;
	//} 

	//last_hard_P0_stanje = curr_hard_P0_stanje;
	//P0_stanje = last_hard_P0_stanje;
					
	if((curr_P0 & pin) == (last_P0 & pin)) {
		++(*deb_cnt);
		if(*deb_cnt == 120){	   		 // 120 za 30ms
		 	// 30 ms
			*deb_cnt = 0;
			curr_soft_P0 &= ~(pin);	// ocistimo ga
			curr_soft_P0 |= (curr_P0 & pin);
		}
	} else{
		*deb_cnt = 0;
	}
	return curr_soft_P0;
} 