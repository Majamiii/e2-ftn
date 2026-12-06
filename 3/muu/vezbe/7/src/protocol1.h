#ifndef PROTOCOL1_H
#define PROTOCOL1_H

#include <stdint.h>

#define MAX_MSG 20
#define START_CHAR '('
#define END_CHAR ')'

bit receive_msg();
uint8_t* parse();

#endif