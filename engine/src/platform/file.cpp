#include <engine/file.h>
#include <engine/exception.h>
#include <fstream>

namespace Engine {

std::vector<byte> File::read(const str &file, const bool &binary)
{
    std::ifstream fs;
    std::ios::openmode mode = std::ios::in;
    if (binary) {
        mode |= std::ios::binary;
    }
    fs.open(file, mode);

    if (!fs.is_open()) {
        throw Exception("Error opening file " + file);
    }

    std::vector<byte> buf {std::istreambuf_iterator(fs), {}};

    fs.close();

    return buf;
} 

}