#include "AI simulated CPU scheduling.h"

int main() {
    try {
        CPUSimulator sim;
        sim.run();
    }
    catch (...) {
        cout << "[FATAL ERROR] Program"
            << " terminated\n";
    }
    return 0;
}