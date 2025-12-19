cmake_minimum_required(VERSION 3.10)
project(CPP-OOP-LABS VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src/include)

add_executable(lab
    src/main.cpp
    src/core/game.cpp
    src/core/battle_visitor.cpp
    src/core/dungeon.cpp
    src/core/npc_factory.cpp
    src/core/npc.cpp
    src/core/observer_console.cpp
    src/core/observer_file.cpp
    src/core/point.cpp
    src/core/dragon.cpp
    src/core/elf.cpp
    src/core/druid.cpp
    src/core/random.cpp
    src/core/task_queue.cpp
    src/core/thread_safe_cout.cpp
)

target_compile_features(lab PRIVATE cxx_std_20)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
    src/tests/unit.cpp
    src/tests/battle_visitor.cpp
    src/tests/dungeon.cpp
    src/tests/npc_factory.cpp
    src/tests/observer_console.cpp
    src/tests/observer_file.cpp
    src/tests/point.cpp
    src/tests/dragon.cpp
    src/tests/elf.cpp
    src/tests/druid.cpp
    src/tests/game.cpp
    src/tests/task_queue.cpp
    src/tests/thread_safe_cout.cpp
    
    src/core/game.cpp
    src/core/battle_visitor.cpp
    src/core/dungeon.cpp
    src/core/npc_factory.cpp
    src/core/npc.cpp
    src/core/observer_console.cpp
    src/core/observer_file.cpp
    src/core/point.cpp
    src/core/dragon.cpp
    src/core/elf.cpp
    src/core/druid.cpp
    src/core/random.cpp
    src/core/task_queue.cpp
    src/core/thread_safe_cout.cpp
)

target_compile_features(tests PRIVATE cxx_std_20)
target_link_libraries(tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)