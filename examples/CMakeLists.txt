add_executable(minimal_window minimal_window.c)
target_link_libraries(minimal_window PRIVATE libcocoa)

add_executable(simple_window simple_window.c)
target_link_libraries(simple_window PRIVATE libcocoa)

add_executable(button_example button_example.c)
target_link_libraries(button_example PRIVATE libcocoa)

add_executable(text_input text_input.c)
target_link_libraries(text_input PRIVATE libcocoa)

add_executable(open_file open_file.c)
target_link_libraries(open_file PRIVATE libcocoa)

add_executable(choose_save_path choose_save_path.c)
target_link_libraries(choose_save_path PRIVATE libcocoa)
