#include "nvboard.h"
#include "Valu.h"

void nvboard_bind_all_pins(Valu* top);

int main() {
    Valu* alu = new Valu();
    nvboard_bind_all_pins(alu);

    nvboard_init();
    while (1) {
        nvboard_update();
        alu->eval();
    }
    nvboard_quit();

    return 0;
}
