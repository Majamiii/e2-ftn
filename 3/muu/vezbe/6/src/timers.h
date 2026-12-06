#ifndef TIMERS_H
#define TIMERS_H

void initTIM0(uint8_t mod, uint16_t reg_cnt, uint16_t soft_cnt);
void toggleTIM0_IT(uint8_t on_off);							   
void resetTIM0(void);											   
void toggleTIM0(uint8_t on_off);

void initTIM1(uint8_t mod, uint8_t reg_cnt, uint16_t soft_cnt);
void toggleTIM1_IT(uint8_t on_off);							   
void resetTIM1(void);											   
void toggleTIM1(uint8_t on_off);
void setTIM1_speed(uint16_t soft_cnt);
uint8_t debouncing(uint8_t curr_P0, uint8_t last_P0, uint8_t curr_soft_P0, uint8_t pin, uint8_t *cnt);

//void TIM0_IT(void) interrupt 1;
//void TIM0_IT(void) interrupt 3;

extern volatile bit tim0_1s;
extern volatile bit tim1_2s;	
// extern volatile bit tim1_10s;
extern volatile bit tim1_250us;
extern volatile uint8_t debounce_cnt_start; 
extern volatile uint8_t debounce_cnt_program;
extern volatile uint8_t debounce_cnt_speed;	
extern volatile uint8_t debounced_P0;
#endif