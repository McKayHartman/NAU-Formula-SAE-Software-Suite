include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0        # pin a release; check GitHub for the latest
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(chimera_tests
    VehicleDataWrapperTest.cpp
)
target_link_libraries(chimera_tests PRIVATE chimera_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(chimera_tests)