#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(FlowConvertionsTest, AsDataFlow) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto flow = AsDataFlow(input);
    ASSERT_THAT(flow, testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(FlowConvertionsTest, AsVector) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAreArray(std::vector<int>{1, 2, 3, 4, 5}));
}

TEST(FlowConvertionsTest, AsDataFlowWithStrings) {
    std::vector<std::string> input = {"apple", "banana", "cherry"};
    auto flow = AsDataFlow(input);
    ASSERT_THAT(flow, testing::ElementsAre("apple", "banana", "cherry"));
}

TEST(FlowConvertionsTest, AsVectorWithDoubles) {
    std::vector<double> input = {1.1, 2.2, 3.3, 4.4};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAreArray(std::vector<double>{1.1, 2.2, 3.3, 4.4}));
}
