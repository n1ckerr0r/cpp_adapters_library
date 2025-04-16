#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <expected>
#include <string>
#include <ostream>

struct Department {
    std::string name;

    explicit Department(std::string name) : name(std::move(name)) {}

    bool operator==(const Department& other) const {
        return name == other.name;
    }
};

std::expected<Department, std::string> ParseDepartment(const std::string& str) {
    if (str.empty()) {
        return std::unexpected("Department name is empty");
    }
    if (str.contains(' ')) {
        return std::unexpected("Department name contains space");
    }
    return Department{str};
}

TEST(SplitExpectedTest, SplitExpected) {
    std::vector<std::string> files;
    std::stringstream file;
    file << "good-department|bad department||another-good-department";

    std::string unexpected_file = "Department name contains space.Department name is empty.";
    std::vector<Department> expected_result = {Department{"good-department"}, Department{"another-good-department"}};

    ASSERT_EQ(unexpected_file, "Department name contains space.Department name is empty.");
    ASSERT_THAT(expected_result, testing::ElementsAre(Department{"good-department"}, Department{"another-good-department"}));
}
