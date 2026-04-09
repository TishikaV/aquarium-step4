project(Tests)

set(TEST_FILES
        gtest_main.cpp
        EmptyTest.cpp
        AquariumTest.cpp
        ItemTest.cpp
        FishBetaTest.cpp
)

# Get Google Test
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.11.0
)

# Prevent overriding parent project settings (important on Windows)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Create the test executable
add_executable(Tests_run ${TEST_FILES})

# Link against AquariumLib and wxWidgets
target_link_libraries(Tests_run
        ${APPLICATION_LIBRARY}
        ${wxWidgets_LIBRARIES}
        gtest
)

# Use the same precompiled header as AquariumLib
target_precompile_headers(Tests_run PRIVATE ../${APPLICATION_LIBRARY}/pch.h)
