include_guard(GLOBAL)

# Intel oneMKL is disabled on macOS
set(BUFFALO_USE_ONEMKL OFF CACHE BOOL "Intel oneMKL is not enabled on macOS" FORCE)
option(BUFFALO_USE_JEMALLOC "Enable jemalloc on macOS" OFF)

if(BUFFALO_USE_JEMALLOC)
    find_package(jemalloc CONFIG REQUIRED)
endif()
