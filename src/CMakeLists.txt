set(LIBCOCOA_SOURCES
    common/objc_utils.c
    appkit/application.c
    appkit/lifecycle.c
    appkit/window.c
    appkit/view.c
    appkit/control.c
    appkit/text_field.c
    appkit/button.c
    appkit/alert.c
    appkit/menu.c
    appkit/open_panel.c
    appkit/save_panel.c
    foundation/url.c
)

add_library(libcocoa STATIC ${LIBCOCOA_SOURCES})

target_include_directories(libcocoa
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(libcocoa PUBLIC
    "-framework Cocoa"
    "-lobjc"
)

set_target_properties(libcocoa PROPERTIES
    OUTPUT_NAME "cocoa"
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)
