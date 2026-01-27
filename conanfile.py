from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMakeDeps, CMakeToolchain


class HM11DriverConan(ConanFile):
    name = "hm11-driver"
    version = "1.0.0"
    license = "MIT"
    author = "HM11 Driver Migration Team"
    description = "HM-11 Bluetooth Low Energy driver migrated from Ada to C++"
    topics = ("bluetooth", "ble", "hm11", "embedded", "stm32")
    settings = "os", "compiler", "build_type", "arch"

    def requirements(self):
        """Declare package dependencies"""
        self.requires("fmt/10.1.1")
        self.requires("spdlog/1.12.0")
        self.requires("gtest/1.14.0")

    def build_requirements(self):
        """Declare build-time dependencies"""
        self.tool_requires("cmake/3.27.1")

    def configure(self):
        """Configure package options based on Ada migration needs"""
        # Configure spdlog
        self.options["spdlog"].shared = False
        self.options["spdlog"].header_only = False

        # Configure fmt
        self.options["fmt"].shared = False
        self.options["fmt"].header_only = False

        # Configure gtest
        self.options["gtest"].shared = False

        # Optimize for safety-critical embedded code
        if self.settings.build_type == "Debug":
            # Enable debug symbols and runtime checks
            pass

    def layout(self):
        """Define the project layout for Conan"""
        cmake_layout(self)

    def generate(self):
        """Generate build system files"""
        # Generate CMake dependency files
        deps = CMakeDeps(self)
        deps.generate()

        # Generate CMake toolchain
        tc = CMakeToolchain(self)

        # Enable clang-tidy integration
        tc.variables["CMAKE_EXPORT_COMPILE_COMMANDS"] = True

        # Set build type specific options
        if self.settings.build_type == "Debug":
            tc.variables["CMAKE_BUILD_TYPE"] = "Debug"
        elif self.settings.build_type == "Release":
            tc.variables["CMAKE_BUILD_TYPE"] = "Release"

        tc.generate()
