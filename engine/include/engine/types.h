#pragma once
#include <string>

typedef unsigned char uint_8;
typedef signed char int_8;
typedef uint_8 byte;

typedef unsigned short uint_16;
typedef signed short int_16;

typedef unsigned int uint_32;
typedef signed int int_32;

typedef unsigned long long uint_64;
typedef signed long long int_64;

typedef char* cstr;
typedef std::string str;

// forward declarations
struct SDL_Window;
struct VkExtent2D;

struct VkInstance_T;
using VkInstance = VkInstance_T*;

struct VkSurfaceKHR_T;
using VkSurfaceKHR = VkSurfaceKHR_T*;