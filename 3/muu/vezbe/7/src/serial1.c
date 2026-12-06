#include <at89c51rc2.h>
#include "serial1.h"

uint8_t* transmit_buffer;
volatile bit transmit_done = 1;

char receive_buffer[MAX_BUFFER];
uint8_t read_index;
uint8_t write_index;

void init_Serial(uint8_t mode, uint8_t brl, uint8_t smod1, uint8_t spd){
	PCON &= ~((1 << 7) | (1 << 6));
	PCON |= (smod1 << 7);

	SCON &= ~((1 << 7) | (1 << 6) | (1 << 4));
	SCON |= ((mode << 6) | (1 << 4));

	BRL = brl;

	BDRCON &= ~( (1 << 4) | (1 << 3) | (1 << 2) | (1 << 1));
	BDRCON |= ( (1 << 4) | (1 << 3) | (1 << 2) | (spd << 1));

	CKCON0 &= ~(1);
}

void toggle_Serial_IT(bit on_off){
 	ES = on_off;
}

void Serial_IT(void) interrupt 4{
	if(TI){
		++transmit_buffer;
		if(*transmit_buffer != '\0'){
			SBUF = *transmit_buffer;
		} else {
		 	transmit_done = 1;
		}

		TI = 0;
	}

	if(RI){
		receive_buffer[write_index] = SBUF;
		write_index = (write_index + 1) % MAX_BUFFER;

		if(write_index == read_index){
		 	read_index = (read_index + 1) % MAX_BUFFER;
		}

	 	RI = 0;
	}
}

uint8_t read_byte(){
	uint8_t byte;
	ES = 0;

	byte = receive_buffer[read_index];
	read_index = (read_index + 1) % MAX_BUFFER;

	ES = 1;

	return byte;

}

bit send_msg(uint8_t* msg){
	if(!transmit_done){
	 	return 0;
	}
	transmit_buffer = msg;
	SBUF = *msg;
	transmit_done = 0;

	return 1;
}

bit check_receive_buffer(){
	return write_index != read_index;
}




