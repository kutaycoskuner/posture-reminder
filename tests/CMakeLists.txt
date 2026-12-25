# -----------------------------------------------------------------------------------------
#   author          : Kutay Coskuner
#   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
#   last update     : 2026-12-25
#   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
#                     Check outputs before relying on them.
# -----------------------------------------------------------------------------------------
# tests/CMakeLists.txt -- unit tests, run by ctest.

find_package(Qt6 6.5 REQUIRED COMPONENTS Test)

foreach(name placement settings)
    qt_add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE posture_core Qt6::Test posture_warnings)
    add_test(NAME ${name} COMMAND test_${name})
endforeach()
