#include "iniforge.h"

int test() {
    // --- Init ---
    Cfg* cfg = cfg_init("../test.ini");
    if (cfg == NULL) {
        return 1;
    }

    // --- Types ---
    char* str_type = cfg_get(cfg, "GLOBAL", "name");
    int int_type = cfg_get_int(cfg, "GLOBAL", "int");
    float float_type = cfg_get_float(cfg, "GLOBAL", "float");
    double double_type = cfg_get_double(cfg, "GLOBAL", "double");

    // --- Cleanup ---
    cfg_free(cfg);
    return 0;
}

int main(void) {
    return test();
}
