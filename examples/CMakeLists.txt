add_executable(minimal_window minimal_window.c)
target_link_libraries(minimal_window PRIVATE libcocoa)

add_executable(simple_window simple_window.c)
target_link_libraries(simple_window PRIVATE libcocoa)

add_executable(button_example button_example.c)
target_link_libraries(button_example PRIVATE libcocoa)

add_executable(text_input text_input.c)
target_link_libraries(text_input PRIVATE libcocoa)
