#include "iniforge.hpp"

int test() {
    // --- Init ---
    CfgCPP cfg("../test.ini");

    // --- Section ---
    CfgSection* section = cfg.findSection("GLOBAL");
    if (section == NULL) {
        return 1;
    }

    // --- Section fields ---
    (void)section->section; // Section name ("GLOBAL")
    (void)section->count;   // Number of key-value pairs in section
    (void)section->entries; // Array of key-value entries
    CFGFORGE_VERSION;

    return 0;
}

int main() {
    return test();
}
