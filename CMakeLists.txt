cmake_minimum_required(VERSION 3.20)
project(amiup LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

include(FetchContent)
set(HTTPLIB_REQUIRE_OPENSSL ON)
FetchContent_Declare(
    httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG        v0.20.0
)
FetchContent_MakeAvailable(httplib)

find_package(OpenSSL REQUIRED)

add_executable(amiup src/main.cpp)
target_include_directories(amiup PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(amiup PRIVATE httplib::httplib OpenSSL::SSL OpenSSL::Crypto)

if(MSVC)
    target_compile_options(amiup PRIVATE /W4)
    target_link_libraries(amiup PRIVATE ws2_32)
    if(ENABLE_SANITIZERS)
        target_compile_options(amiup PRIVATE /fsanitize=address)
    endif()
else()
    target_compile_options(amiup PRIVATE -Wall -Wextra -Wpedantic)
    if(ENABLE_SANITIZERS)
        target_compile_options(amiup PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(amiup PRIVATE -fsanitize=address,undefined)
    endif()
endif()
