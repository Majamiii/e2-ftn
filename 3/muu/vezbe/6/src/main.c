#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "gpio.h"
#include "timers.h"
#include "utils.h"

// BLR
// decimalan 253
// 247 238

int main(void){
	uint8_t P2_stanje = 0x00;
	uint8_t curr_hard_P0_stanje = 0xFF;
    uint8_t last_hard_P0_stanje = 0xFF; 
    uint8_t curr_soft_P0_stanje = 0xFF;
    uint8_t last_soft_P0_stanje = 0xFF;

	uint8_t change_state = 0;
	uint8_t running=0;
	bit start = 0;       
	uint8_t which_program = 0;   
	uint8_t which_speed = 1;     
	uint8_t load_program = 1;     // 1 = treba ucitati pocetno stanje programa

	uint8_t lower_4_bites = 0x01; // donja 4 bita za program 3
	uint8_t to_left = 1;          // smer za program 3

	uint8_t reload = 256 - 230;          // 1.085 micros je jedan ciklus, pa je 230x1.085 250ms
	uint16_t soft_cnt_speed1 = 4000;     // 1s
	uint16_t soft_cnt_speed2 = 2000;     // 500 ms	
	uint16_t soft_cnt_speed3 = 1000;     // 250 ms

	init();
	initTIM1(2, reload, soft_cnt_speed1);   // tajmer 1, 8-bitni auto reload
	toggleTIM1_IT(1);
	
	curr_hard_P0_stanje = get_P0();
	last_hard_P0_stanje = curr_hard_P0_stanje;
	curr_soft_P0_stanje = last_hard_P0_stanje;
	last_soft_P0_stanje = last_hard_P0_stanje;

	while(true){
		curr_soft_P0_stanje = debounced_P0;
		
		// PRVO DUGME  : START/STOP
		if(!(curr_soft_P0_stanje & 0x01) && (last_soft_P0_stanje & 0x01)){
		 	start = !start;
		}

		// DRUGO DUGME : KOJI PROGRAM
		if(!(curr_soft_P0_stanje & 0x02) && (last_soft_P0_stanje & 0x02)){
        	which_program = (which_program+1) % 4;
        	load_program = 1;
    	}

		// TRECE DUGME : BRZINA
		if(!(curr_soft_P0_stanje & 0x04) && (last_soft_P0_stanje & 0x04)){
        	which_speed = which_speed % 3 + 1;
        	if(which_speed == 1){
            	setTIM1_speed(soft_cnt_speed1);
        	}else if (which_speed == 2){
				setTIM1_speed(soft_cnt_speed2);
			}else{
            	setTIM1_speed(soft_cnt_speed3);
        	}
    	}

		last_soft_P0_stanje = curr_soft_P0_stanje;

		// ucitavanje pocetnog stanja izabranog programa
		if(load_program){
			load_program = 0;
			if(which_program == 0){
				P2_stanje = 0x00;
			}else if(which_program == 1){
				P2_stanje = 0x01;
			}else if(which_program == 2){
				lower_4_bites = 0x01;
				to_left = 1;
				P2_stanje = 0x81;
			}else{
				P2_stanje = 0x00;
			}
		}

		// jedan korak programa na svaki istek tajmera
		if(tim1_2s){
			tim1_2s = 0;
			if(start){
				if(which_program == 0){
					P2_stanje = ~P2_stanje;
				}else if(which_program == 1){
					P2_stanje = program_2(P2_stanje);
				}else if(which_program == 2){
					P2_stanje = program_3(P2_stanje, lower_4_bites, to_left);
					lower_4_bites = P2_stanje & 0x0F;
					if(lower_4_bites == 0x08){ to_left = 0; }
					if(lower_4_bites == 0x01){ to_left = 1; }
				}else{
					if(P2_stanje == 0xFF){
						P2_stanje = 0x00;
					}else{
						P2_stanje = (P2_stanje << 1) | 0x01;
					}
				}
			}
		}

		// zaustavljanje nakon 10s ukupno
		/*
		if(tim1_10s){
		 	tim1_10s = 0;
			running = 0;
			P2_stanje = 0x00;
		}
		*/

		set_P2(P2_stanje);
	}

	return 0;
}