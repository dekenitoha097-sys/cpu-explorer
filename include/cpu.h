#ifndef CPU_H
#define CPU_H

#define MAX_RAM 4096
#define MAX_REGISTER 4

#define DATA_START   0x0000
#define DATA_SIZE    1024
#define DATA_END     (DATA_START + DATA_SIZE - 1)

#define CODE_START   0x0400
#define CODE_SIZE    2048
#define CODE_END     (CODE_START + CODE_SIZE - 1)

#define STACK_START  0x0C00
#define STACK_SIZE   1024
#define STACK_END    (STACK_START + STACK_SIZE - 1)
#define STACK_TOP STACK_END

#include <stdint.h>
#include <stdbool.h>

typedef struct 
{
    uint16_t PC;
    uint16_t SP;
    uint16_t IR;

    uint16_t V[MAX_REGISTER];

    uint8_t ram[MAX_RAM];
    uint8_t ZF; 
    uint8_t CF; 

    bool running;

} CPU;

void init_cpu(CPU *cpu);
void cycle(CPU *cpu);

#endif