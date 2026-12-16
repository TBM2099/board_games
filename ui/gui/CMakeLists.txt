cmake_minimum_required(VERSION 3.16)
project(BoardGamesGUI CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# جذر المشروع (ui/gui -> ui -> الجذر)
get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

# كل ملفات الألعاب
file(GLOB GAME_SRC "${ROOT}/games/*/*.cpp")

# كل ملفات الواجهة ما عدا النسخة القديمة
file(GLOB GUI_SRC "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER GUI_SRC EXCLUDE REGEX "XO-Windows\\.cpp$")

add_executable(BoardGamesGUI WIN32 ${GAME_SRC} ${GUI_SRC})

target_link_libraries(BoardGamesGUI PRIVATE user32 gdi32)

# ربط ثابت حتى يعمل الملف خارج MSYS2 دون ملفات DLL
if(MINGW)
    target_link_options(BoardGamesGUI PRIVATE -static -static-libgcc -static-libstdc++)
endif()

# نسخ القاموس بجانب الملف التنفيذي (إن وجد)
if(EXISTS "${ROOT}/data")
    add_custom_command(TARGET BoardGamesGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${ROOT}/data" "$<TARGET_FILE_DIR:BoardGamesGUI>/data")
endif()