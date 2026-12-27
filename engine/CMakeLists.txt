find_package(Vulkan REQUIRED)
find_package(SDL3 REQUIRED CONFIG)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
add_library(engine STATIC ${ENGINE_SOURCES})

target_include_directories(engine PUBLIC include PRIVATE src)
target_link_libraries(engine PUBLIC Vulkan::Vulkan SDL3::SDL3)