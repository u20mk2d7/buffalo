from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout


class buffalo(ConanFile):
    name = "buffalo"
    version = "0.0.1"
    settings = "os", "compiler", "build_type", "arch"
    description = "Mathematics"

    def requirements(self):
        self.test_requires("jemalloc/5.4.0")
        self.test_requires("gtest/1.18.0")
        self.test_requires("benchmark/1.10.0")
        self.requires("flatbuffers/25.12.19")
        self.requires("armadillo/15.6.2")
        self.requires("eigen/5.0.1")
        self.requires("dlib/19.24.2")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()
        CMakeDeps(self).generate()
