#pragma once
#include <engine/types.h>
#include <stdexcept>

namespace Engine {

class Exception: public std::runtime_error {
public:
    using std::runtime_error::runtime_error;

};

}