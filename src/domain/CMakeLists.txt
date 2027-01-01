# Domain: characters and the rules of the game. Uses only the C++ standard library.
# Header-only so far, hence INTERFACE; becomes a normal library with its first .cpp file.
add_library(companion_domain INTERFACE)
target_include_directories(companion_domain INTERFACE include)
