#include <nvboard.h>
#include <Vtop.h>

Vtop dut;

void nvboard_bind_all_pins(Vtop* top);

int main() {
    nvboard_bind_all_pins(&dut);
    nvboard_init();

    while (nvboard_update()) {
        dut.eval();
    }

    dut.final();
    nvboard_quit();

    return 0;
}
