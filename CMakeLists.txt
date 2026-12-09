cmake_minimum_required(VERSION 3.28)
project(buffalo LANGUAGES C CXX)

# --- Language ------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_TESTING "Build unit tests" ON)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/dependencies.cmake")

# --- Library Target ------------------------------------------------------------
add_library(buffalo_lib STATIC
    src/tick_math.cpp
)

add_library(buffalo::buffalo ALIAS buffalo_lib)

target_compile_features(buffalo_lib PUBLIC cxx_std_23)

target_include_directories(buffalo_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(buffalo_lib
    PRIVATE
        flatbuffers::flatbuffers
        dlib::dlib
        Armadillo::Armadillo
        mlpack::mlpack
        cereal::cereal
)

if(BUFFALO_USE_ONEMKL AND TARGET MKL::MKL)
    target_link_libraries(buffalo_lib PRIVATE MKL::MKL)
endif()

if(BUFFALO_USE_JEMALLOC)
    if(TARGET jemalloc::jemalloc)
        target_link_libraries(buffalo_lib PRIVATE jemalloc::jemalloc)
    elseif(TARGET unofficial::jemalloc::jemalloc)
        target_link_libraries(buffalo_lib PRIVATE unofficial::jemalloc::jemalloc)
    endif()
endif()

target_compile_options(buffalo_lib PRIVATE -Wall -Wextra -Wpedantic)

# --- Install & Tests -----------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS buffalo_lib
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()
