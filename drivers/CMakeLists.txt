cmake_minimum_required(VERSION 3.16)
project(BMBDriverCore LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(bmb_driver_core
  core/registry.cpp
  x86/pci.cpp
  x86/acpi.cpp
  x86/acpi_root.cpp
  x86/madt.cpp
  x86/pic.cpp
  x86/pit.cpp
  x86/multiboot.cpp
  x86/physical_memory.cpp
  x86/boot_memory.cpp
  x86/page_frame_allocator.cpp
  x86/paging.cpp
)
target_include_directories(bmb_driver_core PUBLIC core x86)
add_executable(bmb_driver_tests tests/test_registry.cpp)
target_link_libraries(bmb_driver_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_discovery_tests x86/tests/test_discovery.cpp)
target_link_libraries(bmb_x86_discovery_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_interrupt_timer_tests x86/tests/test_interrupt_timer.cpp)
target_link_libraries(bmb_x86_interrupt_timer_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_acpi_root_tests x86/tests/test_acpi_root.cpp)
target_link_libraries(bmb_x86_acpi_root_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_pci_bar_tests x86/tests/test_pci_bar.cpp)
target_link_libraries(bmb_x86_pci_bar_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_acpi_scan_tests x86/tests/test_acpi_scan.cpp)
target_link_libraries(bmb_x86_acpi_scan_tests PRIVATE bmb_driver_core)
add_executable(bmb_x86_multiboot_tests x86/tests/test_multiboot.cpp)
add_executable(bmb_x86_physical_memory_tests x86/tests/test_physical_memory.cpp)
add_executable(bmb_x86_boot_memory_tests x86/tests/test_boot_memory.cpp)
add_executable(bmb_x86_page_frame_allocator_tests x86/tests/test_page_frame_allocator.cpp)
add_executable(bmb_x86_paging_tests x86/tests/test_paging.cpp)
target_link_libraries(bmb_x86_paging_tests PRIVATE bmb_driver_core)
target_link_libraries(bmb_x86_page_frame_allocator_tests PRIVATE bmb_driver_core)
target_link_libraries(bmb_x86_boot_memory_tests PRIVATE bmb_driver_core)
target_link_libraries(bmb_x86_physical_memory_tests PRIVATE bmb_driver_core)
target_link_libraries(bmb_x86_multiboot_tests PRIVATE bmb_driver_core)
enable_testing()
add_test(NAME bmb_driver_tests COMMAND bmb_driver_tests)
add_test(NAME bmb_x86_discovery_tests COMMAND bmb_x86_discovery_tests)
add_test(NAME bmb_x86_interrupt_timer_tests COMMAND bmb_x86_interrupt_timer_tests)
add_test(NAME bmb_x86_acpi_root_tests COMMAND bmb_x86_acpi_root_tests)
add_test(NAME bmb_x86_pci_bar_tests COMMAND bmb_x86_pci_bar_tests)
add_test(NAME bmb_x86_acpi_scan_tests COMMAND bmb_x86_acpi_scan_tests)
add_test(NAME bmb_x86_multiboot_tests COMMAND bmb_x86_multiboot_tests)
add_test(NAME bmb_x86_physical_memory_tests COMMAND bmb_x86_physical_memory_tests)
add_test(NAME bmb_x86_boot_memory_tests COMMAND bmb_x86_boot_memory_tests)
add_test(NAME bmb_x86_page_frame_allocator_tests COMMAND bmb_x86_page_frame_allocator_tests)
add_test(NAME bmb_x86_paging_tests COMMAND bmb_x86_paging_tests)
