from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMakeDeps, CMakeToolchain


class HM11DriverConan(ConanFile):
    name = "hm11-driver"
    version = "1.0.0"
    settings = "os", "compiler", "build_type", "arch"

    def requirements(self):
        """Specify project dependencies."""
        self.requires("gtest/1.14.0")
        self.requires("fmt/10.1.1")
        self.requires("spdlog/1.12.0")

    def build_requirements(self):
        """Specify build-time tool dependencies."""
        self.tool_requires("cmake/3.27.1")

    def configure(self):
        """Configure dependency options based on Ada migration needs."""
        # Static linking for embedded compatibility
        self.options["spdlog"].shared = False

        # Optimize for safety-critical code
        if self.settings.build_type == "Debug":
            # Enable debug features when building in debug mode
            pass

    def layout(self):
        """Define the project layout for Conan."""
        cmake_layout(self)

    def generate(self):
        """Generate CMake integration files."""
        deps = CMakeDeps(self)
        deps.generate()

        tc = CMakeToolchain(self)
        # Enable clang-tidy integration in the toolchain
        tc.variables["CMAKE_EXPORT_COMPILE_COMMANDS"] = "ON"
        tc.generate()
