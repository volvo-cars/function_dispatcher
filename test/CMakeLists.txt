enable_testing()
add_executable(${PROJECT_NAME}_test dispatcher_test.cpp)

find_package(GTest)

if(NOT TARGET Gtest::gtest)
  message(STATUS "GTest not found, downloading from github")
  FetchContent_Declare(
    GTest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  )
  FetchContent_MakeAvailable(GTest)
endif()

target_link_libraries(${PROJECT_NAME}_test GTest::gtest GTest::gtest_main
                      GTest::gmock ${PROJECT_NAME})

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME}_test TEST_PREFIX ${PROJECT_NAME}_test)
