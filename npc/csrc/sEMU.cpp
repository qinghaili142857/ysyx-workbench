#include <stdint.h>
#include <stdio.h>

uint8_t PC = 0x00;
uint8_t R[4] = {0x00};
uint8_t M[256] = {
    0x86, 0x90, 0xA0, 0xB1,
    0x03, 0x03, 0x17, 0x29,
    0xF9, 0x68, 0xC3
};

void ref_inst_cycle() {
    uint8_t inst = M[PC];
    uint8_t opcode = inst >> 6;
    uint8_t rd = (inst & 0x30) >> 4;
    uint8_t rs1 = (inst & 0x0C) >> 2;
    uint8_t rs2 = inst & 0x03;
    uint8_t shift = (inst & 0x0C) >> 2;
    uint8_t imm = inst & 0x03;
    uint8_t offset = (inst & 0x3C) >> 2;

    if (opcode == 0b11) {
        if (R[0] != R[rs2]) {
            PC += (offset & 0x08) ? (offset | 0xF0) : offset;
        } else {
            PC++;
        }
    } else {
        if (opcode == 0b00) {
            R[rd] = R[rs1] + R[rs2];
        } else if (opcode == 0b10) {
            R[rd] = imm << (shift << 1);
        } else if (opcode == 0b01) {
            printf ("%d\n", R[rd]);
        }
        PC++;
    }
}

uint8_t* ref_get_regs() {
    return R;
}

uint8_t ref_get_pcs() {
    return PC;
}
