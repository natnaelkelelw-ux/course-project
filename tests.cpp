#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <set>
#include <string>
#include <vector>

#include "Algorithms.h"

namespace {

    bool coursesOverlapTest(const Course& a, const Course& b) {
        return (a.start < b.finish) && (b.start < a.finish);
    }

    bool hasNoOverlaps(const std::vector<Course>& courses) {
        for (std::size_t i = 0; i < courses.size(); ++i) {
            for (std::size_t j = i + 1; j < courses.size(); ++j) {
                if (coursesOverlapTest(courses[i], courses[j])) {
                    return false;
                }
            }
        }
        return true;
    }

    long long sumEnrollmentsTest(const std::vector<Course>& courses) {
        long long sum = 0;
        for (const Course& c : courses) {
            sum += c.enrollments;
        }
        return sum;
    }

    void verifySingleRoomSelection(
        const std::vector<Course>& input,
        const std::vector<Course>& selected) {
        CHECK(hasNoOverlaps(selected));
        std::set<std::string> seenIds;
        for (const Course& sel : selected) {
            CHECK(seenIds.insert(sel.id).second);
            bool foundExactMatch = false;
            for (const Course& orig : input) {
                if (orig.id == sel.id &&
                    orig.start == sel.start &&
                    orig.finish == sel.finish &&
                    orig.enrollments == sel.enrollments) {
                    foundExactMatch = true;
                    break;
                }
            }
            CHECK(foundExactMatch);
        }
    }

    void verifyRoomAllocation(
        const std::vector<Course>& input,
        const std::vector<std::vector<Course>>& rooms) {
        if (input.empty()) {
            CHECK(rooms.empty());
            return;
        }

        std::set<std::string> allocatedIds;
        for (const auto& room : rooms) {
            CHECK(!room.empty());
            CHECK(hasNoOverlaps(room));
            for (const Course& c : room) {
                CHECK(allocatedIds.insert(c.id).second);
            }
        }
        CHECK(allocatedIds.size() == input.size());
    }

    void checkAllThreeAgainstExhaustive(const std::vector<Course>& input) {
        REQUIRE(input.size() <= 5);

        std::vector<Course> sortedByFinish = input;
        mergeSort(sortedByFinish);

        std::vector<Course> countRes = selectCourses(sortedByFinish);
        std::vector<std::vector<Course>> roomsRes = allocateClassrooms(input);
        std::vector<Course> enrollRes = selectCoursesDP(sortedByFinish);

        verifySingleRoomSelection(input, countRes);
        verifySingleRoomSelection(input, enrollRes);
        verifyRoomAllocation(input, roomsRes);

        CHECK(countRes.size() == optimalCountExhaustive(input));
        CHECK(roomsRes.size() == minClassroomsExhaustive(input));
        CHECK(sumEnrollmentsTest(enrollRes) == optimalEnrollmentsExhaustive(input));
    }

}  // namespace

TEST_CASE("Empty input case") {
    std::vector<Course> empty;
    checkAllThreeAgainstExhaustive(empty);
    CHECK(selectCourses(empty).empty());
    CHECK(selectCoursesDP(empty).empty());
    CHECK(allocateClassrooms(empty).empty());
}

TEST_CASE("Single course case") {
    std::vector<Course> single = { {"Math", 540, 600, 35} };
    checkAllThreeAgainstExhaustive(single);
}

TEST_CASE("Sample input from assignment") {
    std::vector<Course> sample = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };
    checkAllThreeAgainstExhaustive(sample);

    std::vector<Course> sorted = sample;
    mergeSort(sorted);
    std::vector<Course> countSel = selectCourses(sorted);
    std::vector<Course> dpSel = selectCoursesDP(sorted);

    CHECK(countSel.size() == 2);
    CHECK(sumEnrollmentsTest(dpSel) == 11);
}

TEST_CASE("Touching boundaries and tie-breaking") {
    std::vector<Course> ties = {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };
    checkAllThreeAgainstExhaustive(ties);
}

TEST_CASE("All courses overlapping") {
    std::vector<Course> allOverlap = {
        {"C1", 500, 650, 10},
        {"C2", 520, 640, 25},
        {"C3", 550, 700, 15},
        {"C4", 480, 620, 8}
    };
    checkAllThreeAgainstExhaustive(allOverlap);
}

TEST_CASE("Unsorted input and gap between COUNT and ENROLLMENTS") {
    std::vector<Course> gapCase = {
        {"Long_High_Weight", 540, 660, 100},
        {"Short_1", 540, 570, 20},
        {"Short_2", 570, 600, 20},
        {"Short_3", 600, 630, 20},
        {"Short_4", 630, 660, 20}
    };
    checkAllThreeAgainstExhaustive(gapCase);

    std::vector<Course> sorted = gapCase;
    mergeSort(sorted);
    CHECK(selectCourses(sorted).size() == 4);
    CHECK(sumEnrollmentsTest(selectCoursesDP(sorted)) == 100);
}

TEST_CASE("Room reuse, new room, and tie-breaking in DP") {
    std::vector<Course> roomCase = {
        {"A", 540, 600, 10},
        {"B", 540, 620, 10},
        {"C", 600, 650, 10},
        {"D", 620, 680, 10},
        {"E", 650, 700, 10}
    };
    checkAllThreeAgainstExhaustive(roomCase);
}

TEST_CASE("Exposes buggy adjacent-only p[j] check") {
    // Course A [540, 600] (50) and Course B [600, 660] (50) are non-overlapping,
    // while Course C [590, 670] (70) sits right between them and overlaps both.
    // A naive p[j] check looking only at j - 1 would miss Course A for Course B.
    std::vector<Course> bugCase = {
        {"A", 540, 600, 50},
        {"C", 590, 670, 70},
        {"B", 600, 660, 50}
    };
    checkAllThreeAgainstExhaustive(bugCase);

    std::vector<Course> sorted = bugCase;
    mergeSort(sorted);
    std::vector<Course> dpSel = selectCoursesDP(sorted);
    CHECK(sumEnrollmentsTest(dpSel) == 100);
}