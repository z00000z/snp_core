from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.files import copy
import os


class SnpCoreConan(ConanFile):
    name = "snp_core"
    version = "1.0.0"
    license = "GPL-2.0+"
    author = "Your Name"
    url = "https://github.com/yourusername/snp_core"
    description = "SNP Core C++ DLL Library"
    topics = ("cpp", "dll", "library")
    
    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"
    options = {
        "shared": [True, False],
        "fPIC": [True, False],
    }
    default_options = {
        "shared": True,
        "fPIC": True,
    }
    
    # Sources are located in the same place as this recipe, copy them to the recipe
    exports_sources = "CMakeLists.txt", "src/*", "include/*", "tests/*", "thirdparty/*"

    def requirements(self):
        # Core dependencies
        self.requires("spdlog/1.12.0")
        self.requires("cli11/2.3.2")
        self.requires("nlohmann_json/3.11.2")
        self.requires("openblas/0.3.26")
        
        # Test dependencies
        self.test_requires("gtest/1.14.0")

    def config_options(self):
        if self.settings.os == "Windows":
            self.options.rm_safe("fPIC")

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

    def layout(self):
        # Use build_conan/x64-Release or build_conan/x64-Debug structure
        build_type = str(self.settings.build_type)
        self.folders.build = f"build_conan/x64-{build_type}"
        self.folders.generators = f"build_conan/x64-{build_type}/generators"
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        # Run tests
        cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["snp_core"]
        self.cpp_info.includedirs = ["include"]
        
        # Define DLL paths for consumers
        if self.settings.os == "Windows":
            self.cpp_info.bindirs = ["bin"]
            self.cpp_info.libdirs = ["lib"]
