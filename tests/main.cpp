#include "test_support.h"
#include <iostream>
int main() {
#ifdef USE_UNITTESTPP
    return UnitTest::RunAllTests();
#else
    int errors = 0;
    for (const auto& test : registry()) {
        try {
            test.run();
            std::cout << "PASS " << test.name << "\n";
        } catch (const std::exception& error) {
            ++errors;
            std::cout << "FAIL " << test.name << ": " << error.what() << "\n";
        } catch (...) {
            ++errors;
            std::cout << "FAIL " << test.name << ": unexpected exception\n";
        }
    }
    std::cout << "Total: " << registry().size() << "; passed: "
              << registry().size() - errors << "; failed: " << errors << "\n";
    return errors ? 1 : 0;
#endif
}
