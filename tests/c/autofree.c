#include "iniforge.h"

int test() {
    // --- Init ---
    Cfg* cfg = cfg_init("../test.ini");
    if (cfg == NULL) {
        return 1;
    }

    _iniforge_active_cfg = cfg; /// SUPPORT ONLY ON GCC AND CLANG COMPILERS
    return 0;
}

int main(void) {
    return test();
}
