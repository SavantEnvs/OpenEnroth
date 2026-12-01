# Injected with -DCMAKE_PROJECT_OpenEnroth_INCLUDE=<this file> by mayhem/build.sh (which also passes
# -DOE_MAYHEM_FUZZ_DIR=<this directory>). It runs right after upstream's project() call and defers the
# fuzz-target definitions to the end of the top-level directory, when every upstream library target
# exists — so upstream's CMake files stay untouched.
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL include "${OE_MAYHEM_FUZZ_DIR}/targets.cmake")
