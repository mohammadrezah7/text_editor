cmake_minimum_required(VERSION 3.10)
project(TextEditor)

set(CMAKE_CXX_STANDARD 17)

# همه فایل‌های cpp
file(GLOB CORE_SOURCES "src/core/*.cpp")
file(GLOB CLI_SOURCES "src/cli/*.cpp")

# اجرایی اصلی
add_executable(text_editor ${CORE_SOURCES} ${CLI_SOURCES})

# مسیر include
target_include_directories(text_editor PRIVATE src)

# خروجی
set_target_properties(text_editor PROPERTIES
    OUTPUT_NAME "text_editor"
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)