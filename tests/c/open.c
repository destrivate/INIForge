#include "iniforge.h"

int test() {
    // --- Init ---
    Cfg* cfg = cfg_init("../test.ini");
    if (cfg == NULL) {
        return 1;
    }

    // --- Cleanup ---
    cfg_free(cfg);
    return 0;
}

int main(void) {
    return test();
}
