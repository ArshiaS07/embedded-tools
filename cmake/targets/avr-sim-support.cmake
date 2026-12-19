# The support code linked into every test program for the simulated AVR, as tools::test_support:
# output on USART0 and the exit status line (targets/avr-sim/support.c), and the 16-bit atomics
# that avr-gcc calls (targets/avr/atomic.c).
# Included after each project() call through CMAKE_PROJECT_INCLUDE, so it defines the target once.

if(NOT TARGET tools_test_support)
    cmake_path(SET tools_avr_sim_dir NORMALIZE ${CMAKE_CURRENT_LIST_DIR}/../../targets/avr-sim)
    cmake_path(SET tools_avr_dir NORMALIZE ${CMAKE_CURRENT_LIST_DIR}/../../targets/avr)

    # A failed assert prints its message before abort() (avr-libc's assert.h); for every target
    # of the project, so that asserts in library code print too.
    add_compile_definitions(__ASSERT_USE_STDERR)

    add_library(tools_test_support OBJECT ${tools_avr_sim_dir}/support.c ${tools_avr_dir}/atomic.c)
    target_link_options(tools_test_support INTERFACE -Wl,--wrap=main -Wl,--wrap=abort)
    add_library(tools::test_support ALIAS tools_test_support)
endif()
