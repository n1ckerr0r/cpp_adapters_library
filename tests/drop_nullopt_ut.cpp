#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(DropNulloptTest, DropNullopt) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 3, std::nullopt, 5};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 3, 5));
}

TEST(DropNulloptTest, DropNulloptWithStrings) {
    std::vector<std::optional<std::string>> input = {"apple", std::nullopt, "banana", std::nullopt, "cherry"};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("apple", "banana", "cherry"));
}

TEST(DropNulloptTest, DropNulloptWithDoubles) {
    std::vector<std::optional<double>> input = {1.1, std::nullopt, 3.3, std::nullopt, 5.5};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1.1, 3.3, 5.5));
}
