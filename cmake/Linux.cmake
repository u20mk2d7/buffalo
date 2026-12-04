include_guard(GLOBAL)

option(BUFFALO_USE_ONEMKL "Enable Intel oneMKL on Linux" ON)
option(BUFFALO_USE_JEMALLOC "Enable jemalloc on Linux" ON)

if(BUFFALO_USE_ONEMKL)
    set(MKL_LINK "static")
    set(MKL_INTERFACE "lp64")
    set(MKL_THREADING "intel_thread")
    find_package(MKL CONFIG REQUIRED)
endif()

if(BUFFALO_USE_JEMALLOC)
    find_package(jemalloc REQUIRED)
endif()
