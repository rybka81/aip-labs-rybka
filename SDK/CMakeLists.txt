cmake_minimum_required(VERSION 3.10)

project(SDK)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)
option(SDK_HEADER_ONLY "Build the Boost.Date_Time example without compiled Boost libraries" OFF)

if(NOT DEFINED ENV{WORKSDK})
    message(FATAL_ERROR "Environment variable WORKSDK is not set.")
endif()

# ---------------------------------------------------------------------------
# Boost
#
# BOOST_ROOT -- каталог, в который распакован архив с boost.org
# (https://www.boost.org/users/download/), например $WORKSDK/boost_1_80_0.
#
# Поддерживаются два варианта:
#   1. Библиотеки собраны командой "b2 stage" (или установлены "b2 install") --
#      CMake находит BoostConfig.cmake и доступны все цели Boost::<library>.
#   2. Архив только распакован -- доступны лишь header-only библиотеки
#      (цель Boost::headers).
# ---------------------------------------------------------------------------
set(BOOST_VERSION "1.80.0")
set(BOOST_ROOT "$ENV{WORKSDK}/boost_1_80_0")
file(TO_CMAKE_PATH "${BOOST_ROOT}" BOOST_ROOT)

# Компилируемые библиотеки Boost, которые нужны проекту (например: program_options filesystem).
# Для каждой из них становится доступна цель Boost::<library>.
if(SDK_HEADER_ONLY)
    if(NOT EXISTS "${BOOST_ROOT}/boost/version.hpp")
        message(FATAL_ERROR "Extract Boost ${BOOST_VERSION} into ${BOOST_ROOT} first.")
    endif()
    message(STATUS "Boost header-only mode: ${BOOST_ROOT}")
    add_library(Boost::headers INTERFACE IMPORTED)
    target_include_directories(Boost::headers INTERFACE "${BOOST_ROOT}")
    add_executable(SDK src/headerOnly.cpp)
    target_link_libraries(SDK PRIVATE Boost::headers)
    return()
endif()

set(BOOST_COMPONENTS program_options)
if(BUILD_TESTING)
    list(APPEND BOOST_COMPONENTS unit_test_framework)
endif()

set(Boost_USE_STATIC_LIBS ON) # Линковка со статическими библиотеками (libboost_*.lib / libboost_*.a)

find_package(Boost ${BOOST_VERSION} EXACT CONFIG QUIET
    COMPONENTS ${BOOST_COMPONENTS}
    HINTS
        "${BOOST_ROOT}/stage" # После "b2 stage"
        "${BOOST_ROOT}"       # После "b2 install --prefix=..."
    NO_DEFAULT_PATH
)

if(Boost_FOUND)
    message(STATUS "Boost ${Boost_VERSION} found: ${Boost_DIR}")
else()
    message(FATAL_ERROR
        "Boost ${BOOST_VERSION} not found in ${BOOST_ROOT}.\n"
        "Download boost_1_80_0 archive from https://www.boost.org/users/download/ and unpack it to $ENV{WORKSDK}.\n"
        "Compiled components (${BOOST_COMPONENTS}) must be built with b2, see SDK/manual/sdk.md")
endif()

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------
add_library(SDKDateTime STATIC
    src/DateTime.cpp
    src/ChronoDateTime.cpp
    src/IsoFields.cpp
)
target_include_directories(SDKDateTime PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(SDKDateTime PUBLIC Boost::headers)
target_compile_definitions(SDKDateTime PUBLIC BOOST_ALL_NO_LIB)

add_executable(SDK src/main.cpp)
target_link_libraries(SDK PRIVATE SDKDateTime Boost::program_options)

if(BUILD_TESTING)
    add_executable(SDKUTRunner tests/testMain.cpp)
    target_link_libraries(SDKUTRunner PRIVATE SDKDateTime Boost::unit_test_framework)
    add_test(NAME SDKUTRunner COMMAND SDKUTRunner)
endif()
