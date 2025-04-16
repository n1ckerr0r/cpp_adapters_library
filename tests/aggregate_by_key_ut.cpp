#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

struct Employee {
    uint64_t department_id;
    std::string name;

    bool operator==(const Employee& other) const = default;
};

TEST(AggregateByKeyTest, CountingAggregatedValues) {
    std::vector<std::string> input = {"name4", "name0", "name1", "name0", "name2", "name0", "name1"};

    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& accumulated) { ++accumulated; },
                [](const std::string& token) { return token; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair("name4", 1),
            std::make_pair("name0", 3),
            std::make_pair("name1", 2),
            std::make_pair("name2", 1)
        )
    );
}

TEST(AggregateByKeyTest, AggregatingWithSeveralOutputsForEachKey) {
    std::vector<Employee> employees = {
        {3, "name1"},
        {1, "name1"},
        {1, "name2"},
        {2, "name1"},
        {2, "name2"},
        {2, "name3"}
    };

    auto result =
        AsDataFlow(employees)
            | AggregateByKey(
                std::vector<Employee>{},
                [](const Employee& employee, std::vector<Employee>& accumulated) {
                    if (accumulated.size() == 2) {
                        return;
                    }
                    accumulated.push_back(employee);
                },
                [](const Employee& employee) { return employee.department_id; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair(3, std::vector<Employee>{Employee{3, "name1"}}),
            std::make_pair(1, std::vector<Employee>{Employee{1, "name1"}, Employee{1, "name2"}}),
            std::make_pair(2, std::vector<Employee>{Employee{2, "name1"}, Employee{2, "name2"}})
        )
    );
}

TEST(AggregateByKeyTest, CountingUniqueWords) {
    std::vector<std::string> input = {"apple", "banana", "orange", "apple", "banana", "banana"};

    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& accumulated) { ++accumulated; },
                [](const std::string& token) { return token; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair("apple", 2),
            std::make_pair("banana", 3),
            std::make_pair("orange", 1)
        )
    );
}

struct StudentGrade {
    int student_id;
    std::string name;
    double grade;

    StudentGrade(int id, const std::string& n, double g)
        : student_id(id), name(n), grade(g) {}
};


TEST(AggregateByKeyTest, AveragingGradesForStudents) {
    std::vector<StudentGrade> grades = {
        {1, "John", 90},
        {2, "Jane", 85},
        {1, "John", 88},
        {2, "Jane", 92},
        {3, "Paul", 75},
        {3, "Paul", 80}
    };

    auto result =
        AsDataFlow(grades)
            | AggregateByKey(
                std::pair<double, std::size_t>{0.0, 0},
                [](const StudentGrade& grade, std::pair<double, std::size_t>& accumulated) {
                    accumulated.first += grade.grade;
                    accumulated.second++;
                },
                [](const StudentGrade& grade) { return grade.student_id; }
            )
            | Transform([](const std::pair<int, std::pair<double, std::size_t>>& pair) {
                return std::make_pair(pair.first, pair.second.first / pair.second.second);
            })
    | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair(1, 89.0),
            std::make_pair(2, 88.5),
            std::make_pair(3, 77.5)
        )
    );
}

