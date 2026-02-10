add_executable(pulse_tests
  smoke_test.cpp
)

target_link_libraries(pulse_tests PRIVATE pulse)

add_test(NAME pulse_smoke_test COMMAND pulse_tests)
