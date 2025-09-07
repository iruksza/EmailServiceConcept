cmake_minimum_required(VERSION 3.10)

project(EmailService LANGUAGES CXX C)
set(CMAKE_CXX_STANDARD 17)

find_package(Threads REQUIRED)
option(test "Build all tests." ON)

add_subdirectory(src/Common)
add_subdirectory(src/Messages)
add_subdirectory(src/Accounts)