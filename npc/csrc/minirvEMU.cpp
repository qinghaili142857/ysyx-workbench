#include "minirvEMU.h"
#include <iostream>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#define addi 0b000
#define jalr 0b000
#define add 0b000
#define lw 0b010
#define sw 0b010
#define lbu 0b100
#define sb 0b000

uint32_t PC = 0x00000000;
uint32_t GPR[32];
uint8_t mem[1024];

uint32_t addr_read(uint32_t addr) {

    uint32_t data = 0x0000;

    for (int i = 0; i < 4; i++) {
        data |= (uint32_t)mem[addr + i] << (8 * i);
    }

    return data;
}

void addr_write(uint32_t addr, uint32_t data) {
    for (int i = 0; i < 4; i++) {
        mem[addr + i] = (data >> (8 * i)) & 0xFF;
    }
}

bool ref_inst_cycle() {
    uint32_t next_pc = PC + 4;
    uint32_t inst = addr_read(PC);
    uint8_t opcode = inst & 0x7F;
    uint8_t funct3 = (inst >> 12) & 0x07;
    uint8_t rd = (inst >> 7) & 0x1F;
    uint8_t rs1 = (inst >> 15) & 0x1F;
    uint8_t rs2 = (inst >> 20) & 0x1F;

    uint32_t imm_i = (int32_t)inst >> 20;
    uint32_t imm_u = inst & 0xFFFFF000;
    uint32_t imm_s = ((int32_t)inst >> 20 & 0xFFFFFFE0)
               | ((inst >> 7) & 0x1F);

    switch(opcode) {
        case 0b0000011:
            switch(funct3) {
                case lw:
                    if (rd != 0) GPR[rd] = addr_read(GPR[rs1] + imm_i);
                    break;
                case lbu:
                    if (rd != 0) GPR[rd] = 0x000000FF & mem[GPR[rs1] + imm_i];
                    break;
            }
            break;
        case 0b0010011:
            switch(funct3) {
                case addi:
                    if (rd != 0) GPR[rd] = GPR[rs1] + imm_i;
                    break;
            }
            break;
        case 0b0100011:
            switch(funct3) {
                case sw:
                    addr_write(GPR[rs1] + imm_s, GPR[rs2]);
                break;
                case sb:
                    mem[GPR[rs1] + imm_s] = GPR[rs2] & 0x000000FF;
                break;
            }
            break;
        case 0b0110011:
            switch(funct3) {
                case add:
                    if (rd != 0) GPR[rd] = GPR[rs1] + GPR[rs2];
                    break;
            }
            break;

        case 0b0110111: // lui
            if (rd != 0) GPR[rd] = imm_u;
            break;

        case 0b1100111:
            switch(funct3) {
                case jalr:
                    next_pc = (GPR[rs1] + imm_i) & ~1u;
                    if (rd != 0) GPR[rd] = PC + 4;
                    break;
            }
            break;
        case 0b1110011:
            if (inst == 0x00100073) return false;
            break;
        default: printf("fail\n");
    }

    PC = next_pc;
    return true;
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

    addr_write(0x100, 0x12345678);

    while (ref_inst_cycle()) {
        printf("PC: %08x, "
               "a0: %08x, a1: %08x, a2: %08x, "
               "a3: %08x, a4: %08x\n",
               PC, GPR[10], GPR[11],
               GPR[12], GPR[13], GPR[14]);
        }

    if (GPR[10] == 0x12345678 &&
        GPR[11] == 0x00000078 &&
        GPR[12] == 0x00000056 &&
        GPR[13] == 0x00000034 &&
        GPR[14] == 0x00000012) {
        printf("Test Passed!\n");
    } else {
        printf("Test Failed!\n");
        return 1;
    }

    return 0;
}
