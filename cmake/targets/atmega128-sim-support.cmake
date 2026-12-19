# The support code linked into every test program for the ATmega128A in simavr, as
# tools::test_support: output on USART0 and the exit status line (targets/atmega128/support.c).
# Included after each project() call through CMAKE_PROJECT_INCLUDE, so it defines the target once.

if(NOT TARGET tools_test_support)
    cmake_path(SET tools_atmega128_dir NORMALIZE ${CMAKE_CURRENT_LIST_DIR}/../../targets/atmega128)

    # A failed assert prints its message before abort() (avr-libc's assert.h); for every target
    # of the project, so that asserts in library code print too.
    add_compile_definitions(__ASSERT_USE_STDERR)

    add_library(tools_test_support OBJECT ${tools_atmega128_dir}/support.c)
    target_link_options(tools_test_support INTERFACE -Wl,--wrap=main -Wl,--wrap=abort)
    add_library(tools::test_support ALIAS tools_test_support)
endif()
