cmake_minimum_required(VERSION 3.20)
project ("Bee's Soundboard" CXX)

set(CMAKE_CXX_STANDARD 20)

include_directories(headers)

add_executable(soundboard
    main.cpp
    app.cpp
    my_utils.cpp
    classes/Button.cpp
    classes/Dropdown.cpp
    classes/ButtonContainer.cpp
    classes/TextContainer.cpp
)

set_target_properties(soundboard PROPERTIES
    OUTPUT_NAME "Bee's Soundboard"    
)

target_link_libraries(soundboard PRIVATE
    raylib
    opengl32
    gdi32
    winmm
)

add_custom_command(TARGET soundboard POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/sounds"
    "$<TARGET_FILE_DIR:soundboard>/sounds"
)