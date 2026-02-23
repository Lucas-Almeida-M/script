cmake_minimum_required(VERSION 3.15)
project(BoostManualProject LANGUAGES CXX)

cmake_policy(SET CMP0144 NEW)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BOOST_ROOT "/usr/include/boost/")
set(Boost_NO_BOOST_CMAKE ON)

# 1. REMOVE 'COMPONENTS system'
# We only need the base headers now.
find_package(Boost REQUIRED)

# 1. Find the Boost package and require the specific components
find_package(Boost REQUIRED COMPONENTS thread chrono)

add_executable(script 
               src/main.cpp
               log/logger.cpp
               log/log.cpp
               cli/cli.cpp
              )

# 2. Link the Boost targets to your executable
target_link_libraries(script PRIVATE Boost::thread Boost::chrono)

# 2. Link the header-only target (Boost::boost) instead of Boost::system
target_link_libraries(script PRIVATE Boost::boost)