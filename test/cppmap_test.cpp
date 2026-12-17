#include <gtest/gtest.h>
#include "CppMapTestEnv.h"

#include <vector>

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);

    cppmap::CppMapTestEnv* env = new cppmap::CppMapTestEnv{};
    testing::AddGlobalTestEnvironment(env);

    return RUN_ALL_TESTS();
}