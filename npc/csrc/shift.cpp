#include "nvboard.h"
#include "Vshift.h"

void nvboard_bind_all_pins(Vshift* top);

int main() {
    Vshift* shift = new Vshift();
    nvboard_bind_all_pins(shift);

    nvboard_init();
    while (1) {
        nvboard_update();
        shift->eval();
    }
    nvboard_quit();

    return 0;
}
