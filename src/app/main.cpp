#include "../simulation/simulation.h"



int main(void) {
    Simulation_t simulation;
    simulation.init();
    simulation.run();
    simulation.shutdown();
    return 0;
}
