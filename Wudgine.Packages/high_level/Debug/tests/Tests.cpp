#include "JustTestFolder/DebuggingTest.cpp"

int main() {
    Debug_Tests::DebuggingTest test;
    _w(test.runAllTests());
    return 0;
}
