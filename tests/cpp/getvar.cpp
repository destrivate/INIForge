#include "iniforge.hpp"
#include <string>

int test() {
    // --- Init ---
    CfgCPP cfg("../test.ini");

    // --- Types ---
    std::string str_type = cfg.getString("GLOBAL", "name");
    int int_type = cfg.getInt("GLOBAL", "int");
    float float_type = cfg.getFloat("GLOBAL", "float");
    double double_type = cfg.getDouble("GLOBAL", "double");

    return 0;
}

int main() {
    return test();
}
