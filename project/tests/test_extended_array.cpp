#include <gtest/gtest.h>
#include "extended_array.h"

TEST(ExtArrayTest, EmptyArrayMean)
{
    ExtArray<int> arr(0);
    EXPECT_EQ(arr.mean(), 0);
}

TEST(ExtArrayTest, EmptyArrayMedian)
{
    ExtArray<int> arr(0);
    EXPECT_EQ(arr.median(), 0);
}

TEST(ExtArrayTest, EmptyArrayMode)
{
    ExtArray<int> arr(0);
    EXPECT_EQ(arr.mode().second, 0);
}


TEST(ExtArrayTest, MeanRangeValid)
{
    ExtArray<int> arr = {1, 2, 3, 4};
    EXPECT_DOUBLE_EQ(arr.mean(1, 3), 2.5); 
}

TEST(ExtArrayTest, MeanRangeInvalidOrder)
{
    ExtArray<int> arr = {1, 2, 3};
    EXPECT_THROW(arr.mean(2, 1), std::invalid_argument);
}

TEST(ExtArrayTest, MeanRangeOutOfBounds)
{
    ExtArray<int> arr = {1, 2, 3};
    EXPECT_THROW(arr.mean(0, 5), std::invalid_argument);
}


TEST(ExtArrayTest, CheckSumWrongType)
{
    ExtArray<double> arr = {1.1, 0.0};
    EXPECT_THROW(arr.checkSum(), std::bad_typeid);
}


TEST(ExtArrayTest, CheckSumInvalidContent)
{
    ExtArray<int> arr = {1, 0, 2, 1};
    EXPECT_THROW(arr.checkSum(), std::logic_error);
}


TEST(ExtArrayTest, CheckSumIntCorrect)
{
    ExtArray<int> arr = {1, 0, 1, 1};
    EXPECT_EQ(arr.checkSum(), 3);
}

TEST(ExtArrayTest, CheckSumBoolCorrect)
{
    ExtArray<bool> arr = {true, false, true};
    EXPECT_EQ(arr.checkSum(), 2);
}