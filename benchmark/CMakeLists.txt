include(FetchContent)

find_package(GTest)

if(NOT TARGET Gtest::gtest)
  message(STATUS "GTest not found, downloading from github")
  FetchContent_Declare(
    GTest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  )
  FetchContent_MakeAvailable(GTest)
endif()

FetchContent_Declare(
  benchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG v1.9.2)
FetchContent_MakeAvailable(benchmark)

add_executable(${PROJECT_NAME}_google_benchmark benchmark.cpp)
target_link_libraries(${PROJECT_NAME}_google_benchmark
                      PRIVATE benchmark::benchmark ${PROJECT_NAME})
