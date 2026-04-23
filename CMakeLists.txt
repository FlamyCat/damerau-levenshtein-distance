cmake_minimum_required(VERSION 4.1)
project(damerau_levenshtein_distance)

set(CMAKE_CXX_STANDARD 23)

add_executable(damerau_levenshtein_distance 
  src/main.cpp
  src/damerau_levenshtein.cpp
)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(tests
  src/test.cpp
  src/damerau_levenshtein.cpp
)

target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)
