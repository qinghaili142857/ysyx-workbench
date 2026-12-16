#include "minirvEMU.h"
#include <iostream>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#define addi 0b000
#define jalr 0b000

uint32_t PC = 0x00000000;
uint32_t GPR[32];
uint8_t mem[1024];

uint32_t addr_read(uint32_t pc) {

    uint32_t inst = 0x0000;

    for (int i = 0; i < 4; i++) {
        inst |= mem[pc + i] << (8 * i);
    }

    return inst;
}

void addr_write(uint32_t addr, uint32_t data) {
    for (int i = 0; i < 4; i++) {
        mem[addr + i] = (data >> (8 * i)) & 0xFF;
    }
}

void ref_inst_cycle() {
    uint32_t next_pc = PC + 4;
    uint32_t inst = addr_read(PC);
    uint8_t opcode = inst & 0x7F;
    uint8_t funct3 = (inst >> 12) & 0x07;
    uint8_t rd = (inst >> 7) & 0x1F;
    uint8_t rs1 = (inst >> 15) & 0x1F;
    uint32_t imm_i = (int32_t)inst >> 20;

    switch(opcode) {
        case 0b0010011:
            switch(funct3) {
                case addi:
                    if (rd != 0) GPR[rd] = GPR[rs1] + imm_i;
                    break;
            }
            break;

        case 0b1100111:
            switch(funct3) {
                case jalr:
                    next_pc = (GPR[rs1] + imm_i) & ~1u;
                    if (rd != 0) GPR[rd] = PC + 4;
                    break;
            }
            break;
        default: printf("fail\n");
    }

    PC = next_pc;
}

void load_program(const char *filename) {
    FILE *fp = fopen(filename, "r");

    char line[256];
    unsigned int addr, inst;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%x: %x", &addr, &inst) == 2) {
            addr_write(addr, inst);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    load_program(argv[1]);
    
    while (1) {
        uint32_t old_pc = PC;

        ref_inst_cycle();

        printf("PC: %08x -> %08x, a0: %u, ra: %08x\n",
               old_pc, PC, GPR[10], GPR[1]);

        if (PC == old_pc){
            printf("finish\n");
            break;
        }
    }

    return 0;
}
