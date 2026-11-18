#include <assert.h>
#include <stdint.h>

#include "../include/cpu.h"

static void execute(CPU *cpu, uint16_t opcode)
{
    cpu->PC = CODE_START;
    cpu->running = true;
    cpu->ram[CODE_START] = (uint8_t)(opcode >> 8);
    cpu->ram[CODE_START + 1] = (uint8_t)opcode;
    cycle(cpu);
}

int main(void)
{
    CPU cpu;
    init_cpu(&cpu);

    execute(&cpu, 0x1005);
    assert(cpu.V[0] == 5 && cpu.PC == CODE_START + 2);

    cpu.V[2] = 17;
    execute(&cpu, 0x1502);
    assert(cpu.V[1] == 17);

    cpu.ram[10] = 23;
    execute(&cpu, 0x180A);
    assert(cpu.V[0] == 23);

    cpu.V[1] = 42;
    execute(&cpu, 0x1D0B);
    assert(cpu.ram[11] == 42);

    cpu.V[0] = 5;
    execute(&cpu, 0x2003);
    assert(cpu.V[0] == 8);

    cpu.V[0] = 9;
    cpu.V[2] = 4;
    execute(&cpu, 0x2402);
    assert(cpu.V[0] == 13);

    cpu.V[0] = 7;
    cpu.ram[10] = 2;
    execute(&cpu, 0x280A);
    assert(cpu.V[0] == 9);

    execute(&cpu, 0x3002);
    assert(cpu.V[0] == 7);
    execute(&cpu, 0x5003);
    assert(cpu.V[0] == 21);
    execute(&cpu, 0x4003);
    assert(cpu.V[0] == 7);

    execute(&cpu, 0xA123);
    assert(cpu.IR == 0x0123 && cpu.PC == CODE_START + 2);

    execute(&cpu, 0x2C00);
    assert(!cpu.running && cpu.PC == CODE_START);

    execute(&cpu, 0x0001);
    assert(!cpu.running);
    execute(&cpu, 0x0000);
    assert(!cpu.running);

    return 0;
}
