#include <at89c51rc2.h>
#include "serial1.h"
#include "protocol1.h"

void main(void){
 	uint8_t* odgovor = 0;

	// Inicijalizacija
	init_Serial(1,253,1,0);	// smod=1, spd=0
	EA = 1;
	toggle_Serial_IT(1);

	while(1){
	 	if(receive_msg()){
		 	odgovor = parse();
		}
		// Provera tastera

		if(odgovor != 0){
		 	if(send_msg(odgovor)){
			 	odgovor = 0;
			}
		}
	}
}