# ── Core state vector library ─────────────────────────
add_library(statevector STATIC lib/statevector.cpp)
target_include_directories(statevector PUBLIC ${PROJECT_SOURCE_DIR}/inc/lib)
target_compile_features(statevector PUBLIC cxx_std_20)

add_subdirectory(circuits)
