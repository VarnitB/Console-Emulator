#include "bananaConsole.h"
#include <iostream>

// How to RUN
// make
// ./build/banana

int main()
{
    BananaConsole c("hws/hello_world3.slug");
    // std::cout << std::hex << c.useMemory().address_to_setup() << std::endl;
    c.useCPU().reset();
    // c.useCPU().setPC(c.useMemory().address_to_setup());
    // c.useCPU().run();

    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();
    // c.useCPU().step();

    return 0;
}

// int main(int argc, char* argv[]) {
//     if (argc != 2) {
//         std::cerr << "Usage: " << argv[0] << " <slug_file>" << std::endl;
//         return 1;
//     }

//     BananaConsole c(argv[1]);
//     std::cout << std::hex << c.useMemory().address_to_setup() << std::endl;
//     c.useCPU().setPC(c.useMemory().address_to_setup());
//     c.useCPU().run();
//     return 0;
// }