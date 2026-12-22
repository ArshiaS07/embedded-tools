# tools_add_outcome(<name> <status> [<runner option>...]): builds <name>.c for the target, runs it
# through the target's runner and passes when the runner exits with <status>.
function(tools_add_outcome name status)
    add_executable(${name} ${name}.c)
    target_link_libraries(${name} PRIVATE tools::test_support)
    add_test(NAME ${name}
             COMMAND ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/expect-status ${status}
                     ${CMAKE_CROSSCOMPILING_EMULATOR} ${ARGN} $<TARGET_FILE:${name}>)
endfunction()

tools_add_outcome(outcome_pass 0)
tools_add_outcome(tick_and_atomic 0)

if(CMAKE_SYSTEM_PROCESSOR STREQUAL "avr")
    tools_add_outcome(outcome_fail 3)
    tools_add_outcome(outcome_assert 134)            # targets/avr-sim/support.c
    tools_add_outcome(outcome_hang 125 --timeout 2)  # run/simavr-run: no status line
else()
    tools_add_outcome(outcome_fail 1)                # probe-rs exits with 1 for any failure
endif()
