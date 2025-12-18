cmake_minimum_required(VERSION 4.0)
project(ZippyBlob)

set(CMAKE_CXX_STANDARD 20)

set(STB_DIR "C:\\software\\Cpp\\libraries\\STB\\stb")
include_directories("${STB_DIR}\\include")

add_executable(ZippyBlob
        main.cpp
        ZippyBlob/zippyblob.hpp
        ZippyBlob/core/vector.hpp
        ZippyBlob/core/functions.hpp
        ZippyBlob/core/params.hpp
        ZippyBlob/utils/image.hpp
)

target_include_directories(ZippyBlob PUBLIC ZippyBlob)