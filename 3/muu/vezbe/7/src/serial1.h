#ifndef SERIAL1_H
#define SERIAL1_H

#include <stdint.h>

#define MAX_BUFFER 20

void init_Serial(uint8_t mode, uint8_t brl, uint8_t smod1, uint8_t spd);
void toggle_Serial_IT(bit on_off);
bit send_msg(uint8_t* msg);
bit check_receive_buffer();
uint8_t read_byte();

extern volatile bit transmit_done;

#endif