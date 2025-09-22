cmake_minimum_required(VERSION 3.16)
project(ImageSegmentation)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(OpenVINO_DIR "/opt/intel/openvino_2025.3.0/runtime/cmake")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Find required packages
find_package(OpenCV REQUIRED)
find_package(OpenVINO REQUIRED)
# Include directories
include_directories(${OpenCV_INCLUDE_DIRS})


include(FetchContent)
set(ABSL_ENABLE_INSTALL ON)
set(gRPC_BUILD_TESTS OFF)
FetchContent_Declare(
  absl
  GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
  GIT_TAG        origin/master
  OVERRIDE_FIND_PACKAGE
)
FetchContent_MakeAvailable(absl)


FetchContent_Declare(
  gRPC
  GIT_REPOSITORY https://github.com/grpc/grpc
  GIT_TAG        v1.74.1
)
set(FETCHCONTENT_QUIET OFF)

FetchContent_MakeAvailable(gRPC)
# Add executable
add_executable(image_segmentation 
    src/main.cpp
    src/ImageSegmentation/Algorithms/OneFormerSegmenter.cpp
    src/ImageSegmentation/ImageSegmenters.cpp
)

# Link libraries
target_link_libraries(image_segmentation ${OpenCV_LIBS})
target_link_libraries(image_segmentation openvino::runtime)

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(image_segmentation PRIVATE 
        -Wall 
        -Wextra 
        -Wpedantic
        -O2
    )
endif()

# Optional: Add tests
option(BUILD_TESTS "Build unit tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)
    
    add_executable(segmentation_tests
        tests/test_segmentation.cpp
        ImageSegmentation.cpp
    )
    
    target_link_libraries(segmentation_tests 
        ${OpenCV_LIBS}
        GTest::GTest 
        GTest::Main
    )
    
    add_test(NAME SegmentationTests COMMAND segmentation_tests)
endif()

# Installation
install(TARGETS image_segmentation DESTINATION bin)
install(FILES ImageSegmentation.h DESTINATION include)