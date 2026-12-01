cmake_minimum_required(VERSION 3.16)
project(BMBDriverCore LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(bmb_driver_core
  core/registry.cpp
  x86/pci.cpp
  x86/acpi.cpp
)
target_include_directories(bmb_driver_core PUBLIC core x86)
add_executable(bmb_driver_tests tests/test_registry.cpp)
target_link_libraries(bmb_driver_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_discovery_tests x86/tests/test_discovery.cpp)
target_link_libraries(bmb_x86_discovery_tests PRIVATE bmb_driver_core)
enable_testing()
add_test(NAME bmb_driver_tests COMMAND bmb_driver_tests)
add_test(NAME bmb_x86_discovery_tests COMMAND bmb_x86_discovery_tests)\nadd_test(NAME bmb_x86_interrupt_timer_tests COMMAND bmb_x86_interrupt_timer_tests)
