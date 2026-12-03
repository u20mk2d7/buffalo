include_guard(GLOBAL)

option(BUFFALO_USE_ONEMKL "Enable Intel oneMKL" ON)

find_package(flatbuffers CONFIG REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
find_package(dlib CONFIG REQUIRED)
find_package(Armadillo REQUIRED)
find_package(jemalloc REQUIRED)

if(Armadillo_FOUND AND NOT TARGET Armadillo::Armadillo)
    add_library(Armadillo::Armadillo INTERFACE IMPORTED)
    set_target_properties(Armadillo::Armadillo PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${ARMADILLO_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${ARMADILLO_LIBRARIES}"
    )
endif()

if(BUFFALO_USE_ONEMKL)
    set(MKL_LINK "static")
    set(MKL_INTERFACE "lp64")
    set(MKL_THREADING "intel_thread")
    find_package(MKL CONFIG REQUIRED)
endif()

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    find_package(benchmark CONFIG REQUIRED)
endif()