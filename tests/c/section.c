#include "iniforge.h"

int test() {
    // --- Init ---
    Cfg* cfg = cfg_init("../test.ini");
    if (cfg == NULL) {
        return 1;
    }

    // --- Section ---
    CfgSection* section = cfg_find_section(cfg, "GLOBAL");
    if (section == NULL) {
        cfg_free(cfg);
        return 1;
    }

    // --- Section fields ---
    (void)section->section; // Section name ("GLOBAL")
    (void)section->count;   // Number of key-value pairs in section
    (void)section->entries; // Array of key-value entries

    // --- Cleanup ---
    cfg_free(cfg);
    return 0;
}

int main() {
    return test();
}
