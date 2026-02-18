#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(ReadTest, ByNewLine) {
    std::vector<std::stringstream> files(2);
    files[0] << "1\n2\n3\n4\n5";
    files[1] << "6\n7\n8\n9\n10";
    auto result = AsDataFlow(files) | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadTest, BySpace) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(SimpleTest, JoinKVWithInts) {
    std::vector<KV<int, int>> left = {{0, 10}, {1, 20}, {2, 30}, {3, 40}, {1, 50}};
    std::vector<KV<int, int>> right = {{0, 60}, {1, 70}, {3, 80}};

    auto left_flow = AsDataFlow(left);
    auto right_flow = AsDataFlow(right);
    auto result = left_flow | Join(right_flow) | AsVector();

    ASSERT_THAT(
        result,
        testing::ElementsAre(
            JoinResult<int, int>{10, 60},
            JoinResult<int, int>{20, 70},
            JoinResult<int, int>{30, std::nullopt},
            JoinResult<int, int>{40, 80},
            JoinResult<int, int>{50, 70}
        )
    );
}

TEST(SimpleTest, JoinKVWithDoubles) {
    std::vector<KV<int, double>> left = {{0, 1.1}, {1, 2.2}, {2, 3.3}, {3, 4.4}, {1, 5.5}};
    std::vector<KV<int, double>> right = {{0, 6.6}, {1, 7.7}, {3, 8.8}};

    auto left_flow = AsDataFlow(left);
    auto right_flow = AsDataFlow(right);
    auto result = left_flow | Join(right_flow) | AsVector();

    ASSERT_THAT(
        result,
        testing::ElementsAre(
            JoinResult<double, double>{1.1, 6.6},
            JoinResult<double, double>{2.2, 7.7},
            JoinResult<double, double>{3.3, std::nullopt},
            JoinResult<double, double>{4.4, 8.8},
            JoinResult<double, double>{5.5, 7.7}
        )
    );
}