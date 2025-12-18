#include "package/lib.h"
#include <gtest/gtest.h>


TEST(HelperFunctionTest, GivenTwoInt_WhenAdd_ThanCorrectResult) {
  size_t not_set;
  size_t result= not_set;

  result = 2;

  result = AddTwo(result,3);

  std::cout<<"Print the value of a not set variable: "<<not_set<<std::endl;
  
  EXPECT_EQ(result, 5);
}