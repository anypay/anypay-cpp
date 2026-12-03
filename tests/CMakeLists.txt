include(FetchContent)

find_package(GTest 1.14 CONFIG QUIET)
if(NOT GTest_FOUND)
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.17.0
    GIT_SHALLOW    TRUE)
  FetchContent_MakeAvailable(googletest)
endif()

add_executable(anypay_tests client_test.cpp events_test.cpp)
target_link_libraries(anypay_tests PRIVATE anypay::anypay GTest::gtest_main)
anypay_set_warnings(anypay_tests)

include(GoogleTest)
gtest_discover_tests(anypay_tests)
