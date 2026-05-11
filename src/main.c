#include <stdio.h>
#include "../include/cpu.h"

int main()
{
    CPU cpu;
    init_cpu(&cpu);

    cpu.ram[0] = 200;

    cpu.ram[CODE_START + 0] = 0x10;
    cpu.ram[CODE_START + 1] = 100;

    cpu.ram[CODE_START  + 2] = 0x15;
    cpu.ram[CODE_START + 3] = 0x00;

    cpu.ram[CODE_START + 4] = 0x1A;
    cpu.ram[CODE_START + 5] = 0x00;

    cpu.ram[CODE_START + 6] = 0x00;
    cpu.ram[CODE_START + 7] = 0x00;           

    while (cpu.running)
    {
        cycle(&cpu);
    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
   printf("V0=%d V1=%d V2=% d V3=%d\n",
    cpu.V[0],
    cpu.V[1],
    cpu.V[2],
    cpu.V[3]);

    return 0;
}

/*
    git commit -m "reecriture de isa" -m " avant linstruction mov avait 3 opcode different mais j'ai optimieser avec des sous code"
*/