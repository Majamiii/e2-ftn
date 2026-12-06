#include "protocol1.h"
#include "serial1.h"

uint8_t msg_buffer[MAX_MSG];
uint8_t msg_size = 0;

uint8_t* error_msg = "Greska\r\n";
uint8_t* ok_msg = "OK\r\n";

bit receive_msg(){
	while(check_receive_buffer()){
		uint8_t byte = read_byte();

		if((byte == START_CHAR) | (msg_size == MAX_MSG)){
			msg_size = 0;
		}

		msg_buffer[msg_size] = byte;
		++msg_size;

		if(byte == END_CHAR){
			return 1;
		}
	}

	return 0;
}

uint8_t* parse(){
	uint8_t* odgovor = error_msg;
	
	if((msg_buffer[0] == START_CHAR) && (msg_buffer[msg_size-1] == END_CHAR)){
		if((msg_size == 5) &&
			(msg_buffer[1] == 'I') &&
			(msg_buffer[2] == 'M') &&
			(msg_buffer[3] == 'E')){
			odgovor = "Maja\r\n";
		}
	}

	return odgovor;
}