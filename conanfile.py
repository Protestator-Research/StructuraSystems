from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.files import copy
from conan.tools.env import VirtualBuildEnv
from conan.tools.env import Environment
from conan.tools.apple import XcodeDeps
import os
import re
from sys import platform


class CppStructuraSystemsRecipe(ConanFile):
    name = "StructuraSystems"
    package_type = "application"

    # Optional metadata
    license = "GPL v3"
    author = "Moritz Herzog <herzogm@rptu.de>"
    url = "<Package recipe repository url here, for issues about the package>"
    description = "<Description of digitwester package here>"
    topics = ("<Put some tag here>", "<here>", "<and here>")

    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": True, "fPIC": False}

    # Sources are located in the same place as this recipe, copy them to the recipe
    exports_sources = "CMakeLists.txt", "stucturasystems/*", "mermaid/*", "packaging/*", "LICENSE"

    def requirements(self):
        self.requires("glib/2.86.5", override=True)
        self.requires("boost/[>=1.86.0 <2]")
        self.requires("libcurl/[>=8.4.0 <9]")
        self.requires("nlohmann_json/[>=3.11.3 <3.13]")
        self.requires("md4c/0.5.2")
        self.requires("pcre2/[>=10.44 <11]")
        self.requires("sysmllib/2612.1")
        self.requires("yaml-cpp/0.9.0")
        self.requires("openssl/3.6.5")
        self.requires("antlr4-cppruntime/4.13.2", transitive_headers=True)
        self.requires("qt/6.12.0")

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC
            self.options.shared=True

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")
            self.options["boost/*"].shared = True
            self.options["libcurl/*"].shared = True
            self.options["nlohmann_json/*"].shared = True
            self.options["sysmllib/*"].shared=True
            self.options["yaml-cpp/*"].shared=True
            self.options["md4c/*"].shared=True
            self.options["openssl/*"].shared=True
            self.options["qt/*"].shared = True

        else:
            self.options["boost/*"].shared = False
            self.options["libcurl/*"].shared = False
            self.options["nlohmann_json/*"].shared = False
            self.options["sysmllib/*"].shared=False
            self.options["yaml-cpp/*"].shared=False
            self.options["md4c/*"].shared=False
            self.options["openssl/*"].shared=False
            self.options["qt/*"].shared = False

        self.options["qt/*"].qtdeclarative = True
        self.options["qt/*"].qtshadertools = True
        self.options["qt/*"].with_pq = False
        self.options["qt/*"].with_odbc = False

        if self.settings.os == "Linux":
            # QtKeychain needs Qt DBus on Linux (Secret Service / KWallet backend).
            self.options["qt/*"].with_dbus = True
            # QtKeychain's libsecret backend reports its results through GLib callbacks, which are only
            # dispatched when Qt runs the GLib event loop.
            self.options["qt/*"].with_glib = True
            # Qt locates GLib by path without its transitive dependencies, and every module and libsecret must
            # share one GLib main loop, so GLib has to be a shared library here.
            self.options["glib/*"].shared = True


    
    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.user_presets_path = 'CMakePresets.json'
        # "conan build . --version=2612.1.0" sets the application version. Other values (e.g. "wip" of the continuous
        # build) select the default version; it is always passed so that the CMake cache never keeps an older number.
        # The default is also defined in CMakeLists.txt (STRUCTURA_VERSION): keep both in sync.
        if self.version and re.match(r"^\d+\.\d+\.\d+$", str(self.version)):
            tc.cache_variables["STRUCTURA_VERSION"] = str(self.version)
        else:
            tc.cache_variables["STRUCTURA_VERSION"] = "2612.1.0"
        tc.generate()
        ms = VirtualBuildEnv(self)
        ms.generate()

        # The license texts of all (shared) dependencies are shipped with the installers.
        for dependency in self.dependencies.host.values():
            if not dependency.package_folder:
                continue
            licenses_folder = os.path.join(dependency.package_folder, "licenses")
            if os.path.isdir(licenses_folder):
                copy(self, "*", src=licenses_folder,
                     dst=os.path.join(self.build_folder, "licenses", dependency.ref.name))

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def build_requirements(self):
        qt_tool_options = {"qtdeclarative": True, "qtshadertools": True, "with_pq": False, "with_odbc": False}
        if self.settings.os == "Linux":
            qt_tool_options["with_dbus"] = True
        self.tool_requires("qt/6.12.0", options=qt_tool_options)

        self.tool_requires("cmake/[>=3.30.0 <5]")


    def package(self):
        cmake = CMake(self)
        cmake.install()

    

    
