# ── Catch2 for unit testing ───────────────────────────
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(qsim_tests
  test_statevector.cpp
  test_gates.cpp
)
target_link_libraries(qsim_tests PRIVATE statevector Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(qsim_tests)
