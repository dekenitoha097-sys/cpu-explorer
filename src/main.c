#include <stdio.h>
#include "../include/cpu.h"

int main()
{
    CPU cpu;
    init_cpu(&cpu);

    cpu.ram[0] = 200;

    cpu.ram[CODE_START] = 0x10;
    cpu.ram[CODE_START + 1] = 100;

    cpu.ram[CODE_START + 2] = 0xA0;
    cpu.ram[CODE_START + 3] = 0x00;

    cpu.ram[CODE_START + 4] = 0x60;
    cpu.ram[CODE_START + 5] = 0x00;

    cpu.ram[CODE_START + 6] = 0x00;
    cpu.ram[CODE_START + 7] = 0x00;
    
    while (cpu.running)
    {
        cycle(&cpu);
    }

    printf("Valeur R1 : %d \n",cpu.V[0]);

    return 0;
}