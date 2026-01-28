from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMakeDeps, CMakeToolchain

class HM11MigrationConan(ConanFile):
    name = "hm11-driver"
    version = "1.0.0"
    settings = "os", "compiler", "build_type", "arch"

    def requirements(self):
        """Specify project dependencies."""
        self.requires("boost/1.83.0")
        self.requires("gtest/1.14.0")
        self.requires("fmt/10.2.1")
        self.requires("spdlog/1.12.0")

    def build_requirements(self):
        """Specify build-time dependencies."""
        self.tool_requires("cmake/3.27.1")

    def configure(self):
        """Configure dependency options for safety-critical embedded code."""
        # Configure Boost options based on Ada migration needs
        self.options["boost"].shared = False
        self.options["boost"].without_python = True

        # Use static linking for embedded targets
        self.options["spdlog"].shared = False

        # Optimize for safety-critical code
        if self.settings.build_type == "Debug":
            self.options["boost"].variant = "debug"

    def layout(self):
        """Define project layout for Conan."""
        cmake_layout(self)

    def generate(self):
        """Generate build system files."""
        # Generate CMake dependency information
        deps = CMakeDeps(self)
        deps.generate()

        # Generate CMake toolchain with clang-tidy enabled
        tc = CMakeToolchain(self)
        tc.variables["CMAKE_EXPORT_COMPILE_COMMANDS"] = "ON"
        tc.generate()
