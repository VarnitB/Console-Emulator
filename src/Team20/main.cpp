#include "bananaConsole.h"
#include <iostream>

// How to RUN
// make
// ./build/banana

int main()
{
    BananaConsole c("hws/hello_world3.slug");
    // std::cout << std::hex << c.useMemory().address_to_setup() << std::endl;
    // c.useLogger().configureLogging(true, LogLevel::INFO);
    c.useCPU().reset();
    

    return 0;
}