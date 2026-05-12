#include <stdio.h>
#include "../include/cpu.h"

int main()
{
    CPU cpu;
    init_cpu(&cpu);

    cpu.ram[0] = -3;


    cpu.ram[CODE_START + 0] = 0x10;
    cpu.ram[CODE_START + 1] = 5;

    cpu.ram[CODE_START + 2] = 0x30;
    cpu.ram[CODE_START + 3] = 9;

    

    cpu.ram[CODE_START + 10] = 0x00;
    cpu.ram[CODE_START + 11] = 0x00;

    
    while (cpu.running)
    {
        cycle(&cpu);
    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
   printf("V0=%d V1=%d V2=% d V3=%d\n",
    cpu.V[0],
    cpu.V[1],
    cpu.V[2],
    cpu.V[3]);

    printf("RAM 0 : %d \n",cpu.ram[0]);

    return 0;
}

