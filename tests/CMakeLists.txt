add_executable(libcocoa_smoke smoke.c)
target_link_libraries(libcocoa_smoke PRIVATE libcocoa)

add_test(NAME libcocoa_smoke COMMAND libcocoa_smoke)
set_tests_properties(libcocoa_smoke PROPERTIES TIMEOUT 15)

add_executable(libcocoa_lifecycle lifecycle.c)
target_link_libraries(libcocoa_lifecycle PRIVATE libcocoa)

add_test(NAME libcocoa_lifecycle COMMAND libcocoa_lifecycle)
set_tests_properties(libcocoa_lifecycle PROPERTIES TIMEOUT 15)

add_executable(libcocoa_text_input text_input.c)
target_link_libraries(libcocoa_text_input PRIVATE libcocoa)
add_test(NAME libcocoa_text_input COMMAND libcocoa_text_input)
set_tests_properties(libcocoa_text_input PROPERTIES TIMEOUT 15)
