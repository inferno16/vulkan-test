#pragma once
#include <engine/types.h>
#include <vector>

namespace Engine {

class File {
public:
    File() = delete;
    static std::vector<byte> read(const str &file, const bool &binary = false);
};

}