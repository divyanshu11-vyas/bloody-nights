
env = SConscript("godot-cpp/SConstruct")

env.Append(CPPPATH=["src/"])

sources = Glob("src/*.cpp")

library = env.SharedLibrary( # dll
    "bin/bloody_nights",
    source=sources
)

Default(library)