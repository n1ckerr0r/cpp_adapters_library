#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(TransformTest, PowerOfTwo) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Transform([](int x) { return x * x; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 4, 9, 16, 25));
}

TEST(TransformTest, FromStringToInt) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | Transform([](const std::string& str) { return std::stoi(str); }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
}

TEST(TransformTest, MultiplyByThree) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Transform([](int x) { return x * 3; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(3, 6, 9, 12, 15));
}

TEST(TransformTest, FromStringToDouble) {
    std::vector<std::stringstream> files(3);
    files[0] << "1.1 2.2 3.3";
    files[1] << "4.4 5.5 6.6";
    files[2] << "7.7 8.8 9.9";
    auto result = AsDataFlow(files) | Split(" ") | Transform([](const std::string& str) { return std::stod(str); }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8, 9.9));
}

