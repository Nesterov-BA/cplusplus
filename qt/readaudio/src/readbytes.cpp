#include "readbytes.h"
#include <fstream>
#include <iostream>
#include <iterator>

std::vector<char> read_bytes(std::string filename) {
    std::ifstream input(filename, std::ios::binary);
    std::cout << filename << std::endl;
    std::vector<char> bytes((std::istreambuf_iterator<char>(input)),
                            (std::istreambuf_iterator<char>()));

    input.close();
    return bytes;
}
