add_executable(cppmap_test
    cppmap_test.cpp
    CppMapTestEnv.cpp
    JSONMapTest.cpp
    JSONMapWTest.cpp)

find_package(GTest)

# PROJECT_BINARY_DIR => top/build
target_include_directories(cppmap_test PRIVATE
    ${CMAKE_HOME_DIRECTORY}
    ${GTEST_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/rapidjson/include)

# https://cmake.org/cmake/help/latest/module/FindGTest.html?highlight=gtest
target_link_libraries(cppmap_test PRIVATE
    ${GTEST_LIBRARIES}
    cppmap_compiler_flags)