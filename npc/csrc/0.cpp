#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <cstdio>
#include <cstdlib>
#include <cassert>

int main(int argc, char** argv) {
    VerilatedContext* contextp = new VerilatedContext;
    contextp->commandArgs(argc, argv);

    contextp->traceEverOn(true);

    Vtop* top = new Vtop{contextp};

    VerilatedFstC* tfp = new VerilatedFstC;
    top->trace(tfp, 99);
    tfp->open("waveform.fst");

    for (int i = 0; i < 100 && !contextp->gotFinish(); i++) {
        int a = rand() & 1;
        int b = rand() & 1;

        top->a = a;
        top->b = b;

        top->eval();

        tfp->dump(contextp->time());

        printf("time = %llu, a = %d, b = %d, f = %d\n",
               (unsigned long long)contextp->time(),
               a, b, (int)top->f);

        assert(top->f == (a ^ b));

        contextp->timeInc(1);
    }

    top->final();
    tfp->close();

    delete tfp;
    delete top;
    delete contextp;

    return 0;
}
