#include "Vtop.h"
#include "Vtop___024root.h"
#include "sEMU.h"

void dut_single_circle(Vtop* top) {
    top->clk = 0;
    top->eval();
    top->clk = 1;
    top->eval();
}

int check_regs(const uint8_t *dut_regs,
               const uint8_t *ref_regs) {

    for (int i = 0; i < 4; i++) {
        if (dut_regs[i] != ref_regs[i]) {
            printf("R%d different\n", i);
            printf("DUT: 0x%02X\n", dut_regs[i]);
            printf("REF: 0x%02X\n", ref_regs[i]);
            return 1;
        }
    }

    return 0;
}

int check_pcs (const uint8_t dut_pc, const uint8_t ref_pc) {
    if (dut_pc != ref_pc) {
        printf("dut_pc: %d\n", dut_pc);
        printf("ref_pc: %d\n", ref_pc);
        return 1;
    }
    return 0;
}

int main() {

    Vtop* top = new Vtop;

    for (int i = 0; i < 40; i++) {
        dut_single_circle(top);
        ref_inst_cycle();

        uint8_t dut_regs[4];
        auto &mem = top->rootp->top__DOT__ram_inst__DOT__mem;
        for (int j = 0; j < 4; j++) {
            dut_regs[j] = mem[j];
        }
        uint8_t* ref_regs = ref_get_regs();

        uint8_t dut_pc = top->rootp->top__DOT__pc_addr__DOT__pc_out;
        uint8_t ref_pc = ref_get_pcs();

        int is_diff = check_regs(dut_regs, ref_regs) || check_pcs(dut_pc, ref_pc);

        if (is_diff) {
            printf("wrong\n");
            printf("stop\n");
            break;
        }

        if (i == 39) printf("success\n");
    }

    delete top;

    return 0;
}
