cmake_minimum_required(VERSION 3.10)

project(BasicUT)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

# Исходники приложения
set(BasicUT_SRCS
    src/main.cpp
    src/Converter.cpp
    src/Converter.h
    src/MassConverter.cpp
    src/MassConverter.h
)

add_executable(BasicUT ${BasicUT_SRCS})

# Исходники тестового раннера
set(BasicUT_TESTS_SRCS
    tests/testMain.cpp
    src/Converter.cpp
    src/MassConverter.cpp
)

add_executable(BasicUTRunner ${BasicUT_TESTS_SRCS})

# Регистрация в CTest
add_test(NAME BasicUTRunner COMMAND BasicUTRunner)
target_include_directories(BasicUT PRIVATE src)
target_include_directories(BasicUTRunner PRIVATE src)