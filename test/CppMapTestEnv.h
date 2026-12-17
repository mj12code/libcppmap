#ifndef CPPMAP_TEST_ENV_H
#define CPPMAP_TEST_ENV_H 1

#include <gtest/gtest.h>

namespace cppmap {

class CppMapTestEnv : public testing::Environment {

  virtual ~CppMapTestEnv() = default;

  virtual void SetUp() override;

  virtual void TearDown() override;
};

};

#endif