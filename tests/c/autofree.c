#include "iniforge.h"

int test() {
    Cfg* cfg = cfg_init("../test.ini");
    if (cfg == NULL) {
        return 1;
    }
    _iniforge_active_cfg = cfg;
    return 0;
}

int main(void) {
    return test();
}
