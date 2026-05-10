#include <stdio.h>
#include "../include/cpu.h"

int main()
{
    CPU cpu;
    init_cpu(&cpu);

    cpu.ram[0] = 109;

    cpu.ram[CODE_START] = 0x10;
    cpu.ram[CODE_START + 1] = 70;

    cpu.ram[CODE_START + 2] = 0x21;
    cpu.ram[CODE_START + 3] = 0x00;

    cpu.ram[CODE_START + 4] = 0xA0;
    cpu.ram[CODE_START + 5] = 0x00;

    cpu.ram[CODE_START + 6] = 0x30;
    cpu.ram[CODE_START + 7] = 0x00;

    cpu.ram[CODE_START + 8] = 0x00;
    cpu.ram[CODE_START + 9] = 0x00;
    
    while (cpu.running)
    {
        cycle(&cpu);
    }

    printf("Valeur R1 : %d \n",cpu.V[0]);
    printf("Valeur R2 : %d \n",cpu.V[1]);

    printf("Test Memory mov : %d \n",cpu.V[0]);

    return 0;
}