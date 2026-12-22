# The tooling's own tests: that a test program's failure on a target reaches CTest as a failure. A
# runner that reported a failure as a success would hide every failure in the libraries that use
# it. The libraries do not use this file; they point a preset at cmake/.

cmake_minimum_required(VERSION 3.25)
project(embedded_tools LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wshadow -Wpedantic -Wstrict-prototypes -Wmissing-prototypes
                    -Wconversion -Werror)

enable_testing()
add_subdirectory(tests)
