cmake_minimum_required(VERSION 3.15)
project(bayan VERSION 1.0.0 LANGUAGES CXX)

set(BOOST_ROOT "C:/msys64/ucrt64")
set(Boost_INCLUDE_DIR "${BOOST_ROOT}/include")
set(Boost_LIBRARY_DIR "${BOOST_ROOT}/lib")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS filesystem program_options regex)

add_executable(bayan 
    main.cpp 
    scanner.cpp 
    duplicates.cpp 
    hash.cpp
    chunk_allocator.h
)

target_link_libraries(bayan PRIVATE
  Boost::filesystem
  Boost::program_options
  Boost::regex
)
add_compile_definitions(NOMINMAX)
install(TARGETS bayan RUNTIME DESTINATION bin)