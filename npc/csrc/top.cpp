#include "nvboard.h"
#include "Vtop.h"

void nvboard_bind_all_pins(Vtop* top);

int main() {

    Vtop* top = new Vtop;

    nvboard_bind_all_pins(top);
    nvboard_init();

    top->eval();

    while (1) {
        nvboard_update();
        top->eval();
    }

    top->final();
    nvboard_quit();

    delete top;
    return 0;
}
