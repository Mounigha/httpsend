cmake_minimum_required(VERSION 3.12)
project(HttpSendExample)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

# Method 1: Using installed library (recommended)
# Uncomment these lines if libhttp_send is installed system-wide
# find_library(HTTP_SEND_LIB http_send REQUIRED)
# find_path(HTTP_SEND_INCLUDE http_client.hpp REQUIRED)

# Method 2: Using local library (for development/testing)
# Adjust paths as needed
set(HTTP_SEND_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../build/libhttp_send.so")
set(HTTP_SEND_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/../include")

# Create the example executable
add_executable(upload_example upload_example.cpp)

target_include_directories(upload_example PRIVATE ${HTTP_SEND_INCLUDE})
target_link_libraries(upload_example PRIVATE ${HTTP_SEND_LIB} CURL::libcurl)

# Create a simple test file for upload
add_custom_target(create_test_file
    COMMAND ${CMAKE_COMMAND} -E echo "This is a test file for HTTP upload." > ${CMAKE_CURRENT_BINARY_DIR}/example_file.txt
    COMMENT "Creating test file for upload example"
)

# Make the example depend on the test file
add_dependencies(upload_example create_test_file)