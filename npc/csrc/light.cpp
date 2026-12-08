#include <nvboard.h>
#include <Vlight.h>

void nvboard_bind_all_pins(Vlight* top);

void single_cycle(Vlight* top) {
    top->clk = 0;
    top->eval();
    top->clk = 1;
    top->eval();
}

void reset(int n, Vlight* top) {
    top->rst = 1;
    while (n-- > 0) {
        single_cycle(top);
    }
    top->rst = 0;
}

int main() {
    Vlight* light = new Vlight;

    nvboard_bind_all_pins(light);
    nvboard_init();

    reset(10, light);

    while (1) {
        nvboard_update();
        single_cycle(light);
    }

    return 0;
}
