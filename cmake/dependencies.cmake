include_guard(GLOBAL)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    include("${CMAKE_CURRENT_LIST_DIR}/Linux.cmake")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    include("${CMAKE_CURRENT_LIST_DIR}/MacOS.cmake")
else()
    set(BUFFALO_USE_ONEMKL OFF CACHE BOOL "Disable oneMKL on unsupported OS" FORCE)
    option(BUFFALO_USE_JEMALLOC "Enable jemalloc" OFF)
endif()

find_package(flatbuffers REQUIRED)
find_package(dlib REQUIRED)
find_package(Armadillo REQUIRED)
find_package(flatbuffers REQUIRED)
find_package(mlpack REQUIRED)
find_package(cereal REQUIRED)

if(Armadillo_FOUND AND NOT TARGET Armadillo::Armadillo)
    add_library(Armadillo::Armadillo INTERFACE IMPORTED)
    set_target_properties(Armadillo::Armadillo PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${ARMADILLO_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${ARMADILLO_LIBRARIES}"
    )
endif()

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    find_package(benchmark CONFIG REQUIRED)
endif()
