#include "Algorithms.h"

#include <algorithm>
#include <limits>

namespace {

    bool comesBefore(const Course& a, const Course& b, bool sortByFinish) {
        if (sortByFinish) {
            if (a.finish != b.finish) {
                return a.finish < b.finish;
            }
            if (a.start != b.start) {
                return a.start < b.start;
            }
            return a.id < b.id;
        }
        else {
            if (a.start != b.start) {
                return a.start < b.start;
            }
            if (a.finish != b.finish) {
                return a.finish < b.finish;
            }
            return a.id < b.id;
        }
    }

    void mergeRanges(
        std::vector<Course>& courses,
        std::vector<Course>& temp,
        std::size_t left,
        std::size_t mid,
        std::size_t right,
        bool sortByFinish) {
        std::size_t i = left;
        std::size_t j = mid;
        std::size_t k = left;

        while (i < mid && j < right) {
            if (comesBefore(courses[i], courses[j], sortByFinish)) {
                temp[k++] = courses[i++];
            }
            else {
                temp[k++] = courses[j++];
            }
        }

        while (i < mid) {
            temp[k++] = courses[i++];
        }

        while (j < right) {
            temp[k++] = courses[j++];
        }

        for (std::size_t idx = left; idx < right; ++idx) {
            courses[idx] = temp[idx];
        }
    }

    void mergeSortRecursive(
        std::vector<Course>& courses,
        std::vector<Course>& temp,
        std::size_t left,
        std::size_t right,
        bool sortByFinish) {
        if (right - left <= 1) {
            return;
        }

        std::size_t mid = left + (right - left) / 2;
        mergeSortRecursive(courses, temp, left, mid, sortByFinish);
        mergeSortRecursive(courses, temp, mid, right, sortByFinish);
        mergeRanges(courses, temp, left, mid, right, sortByFinish);
    }

    void mergeSortWithOrder(std::vector<Course>& courses, bool sortByFinish) {
        if (courses.size() <= 1) {
            return;
        }
        std::vector<Course> temp(courses.size());
        mergeSortRecursive(courses, temp, 0, courses.size(), sortByFinish);
    }

    int findPrevLinear(const std::vector<Course>& sortedCourses, std::size_t j) {
        for (std::size_t i = j; i > 0; --i) {
            std::size_t prevIdx = i - 1;
            if (sortedCourses[prevIdx].finish <= sortedCourses[j].start) {
                return static_cast<int>(prevIdx);
            }
        }
        return -1;
    }

    std::vector<Course> solveDPWithPrev(
        const std::vector<Course>& sortedCourses,
        const std::vector<int>& prevIdx) {
        const std::size_t n = sortedCourses.size();
        if (n == 0) {
            return {};
        }

        std::vector<long long> dp(n, 0);
        std::vector<bool> includeCourse(n, false);

        for (std::size_t j = 0; j < n; ++j) {
            long long excludeVal = (j > 0) ? dp[j - 1] : 0;
            long long includeVal = sortedCourses[j].enrollments;
            if (prevIdx[j] >= 0) {
                includeVal += dp[static_cast<std::size_t>(prevIdx[j])];
            }

            if (includeVal > excludeVal) {
                dp[j] = includeVal;
                includeCourse[j] = true;
            }
            else {
                dp[j] = excludeVal;
                includeCourse[j] = false;
            }
        }

        std::vector<Course> chosenReversed;
        std::size_t idx = n;
        while (idx > 0) {
            std::size_t j = idx - 1;
            if (includeCourse[j]) {
                chosenReversed.push_back(sortedCourses[j]);
                if (prevIdx[j] >= 0) {
                    idx = static_cast<std::size_t>(prevIdx[j]) + 1;
                }
                else {
                    idx = 0;
                }
            }
            else {
                idx = j;
            }
        }

        std::vector<Course> chosen(chosenReversed.rbegin(), chosenReversed.rend());
        return chosen;
    }

    bool coursesOverlap(const Course& a, const Course& b) {
        return (a.start < b.finish) && (b.start < a.finish);
    }

    bool subsetHasOverlap(
        const std::vector<Course>& courses,
        const std::vector<std::size_t>& subsetIndices) {
        for (std::size_t i = 0; i < subsetIndices.size(); ++i) {
            for (std::size_t j = i + 1; j < subsetIndices.size(); ++j) {
                if (coursesOverlap(courses[subsetIndices[i]], courses[subsetIndices[j]])) {
                    return true;
                }
            }
        }
        return false;
    }

    void minRoomsBacktrack(
        const std::vector<Course>& courses,
        std::size_t courseIdx,
        std::vector<std::vector<Course>>& rooms,
        std::size_t& bestRooms) {
        if (rooms.size() >= bestRooms) {
            return;
        }
        if (courseIdx == courses.size()) {
            bestRooms = rooms.size();
            return;
        }

        const Course& current = courses[courseIdx];

        for (std::size_t r = 0; r < rooms.size(); ++r) {
            bool overlapsInRoom = false;
            for (const Course& existing : rooms[r]) {
                if (coursesOverlap(existing, current)) {
                    overlapsInRoom = true;
                    break;
                }
            }
            if (!overlapsInRoom) {
                rooms[r].push_back(current);
                minRoomsBacktrack(courses, courseIdx + 1, rooms, bestRooms);
                rooms[r].pop_back();
            }
        }

        rooms.push_back({ current });
        minRoomsBacktrack(courses, courseIdx + 1, rooms, bestRooms);
        rooms.pop_back();
    }

}  // namespace

void mergeSort(std::vector<Course>& courses) {
    mergeSortWithOrder(courses, true);
}

std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {
    std::vector<Course> chosen;
    bool hasChosen = false;
    int lastFinish = 0;

    for (const Course& course : sortedCourses) {
        if (!hasChosen || course.start >= lastFinish) {
            chosen.push_back(course);
            lastFinish = course.finish;
            hasChosen = true;
        }
    }

    return chosen;
}

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {
    if (courses.empty()) {
        return {};
    }

    std::vector<Course> sortedCourses = courses;
    mergeSortWithOrder(sortedCourses, false);

    std::vector<std::vector<Course>> rooms;
    std::vector<int> roomLastFinish;

    for (const Course& course : sortedCourses) {
        bool foundRoom = false;
        std::size_t bestRoomIdx = 0;
        int earliestFinish = 0;

        for (std::size_t r = 0; r < rooms.size(); ++r) {
            if (roomLastFinish[r] <= course.start) {
                if (!foundRoom || roomLastFinish[r] < earliestFinish) {
                    foundRoom = true;
                    bestRoomIdx = r;
                    earliestFinish = roomLastFinish[r];
                }
            }
        }

        if (foundRoom) {
            rooms[bestRoomIdx].push_back(course);
            roomLastFinish[bestRoomIdx] = course.finish;
        }
        else {
            rooms.push_back({ course });
            roomLastFinish.push_back(course.finish);
        }
    }

    return rooms;
}

std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses) {
    const std::size_t n = sortedCourses.size();
    std::vector<int> prevIdx(n, -1);
    for (std::size_t j = 0; j < n; ++j) {
        prevIdx[j] = findPrevLinear(sortedCourses, j);
    }
    return solveDPWithPrev(sortedCourses, prevIdx);
}

std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {
    const std::size_t n = courses.size();
    if (n == 0) {
        return 0;
    }

    std::size_t bestCount = 0;
    const std::size_t totalMasks = static_cast<std::size_t>(1) << n;

    for (std::size_t mask = 0; mask < totalMasks; ++mask) {
        std::vector<std::size_t> subset;
        for (std::size_t i = 0; i < n; ++i) {
            if ((mask & (static_cast<std::size_t>(1) << i)) != 0) {
                subset.push_back(i);
            }
        }
        if (!subsetHasOverlap(courses, subset)) {
            bestCount = std::max(bestCount, subset.size());
        }
    }

    return bestCount;
}

std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {
    if (courses.empty()) {
        return 0;
    }

    std::vector<std::vector<Course>> rooms;
    std::size_t bestRooms = courses.size();
    minRoomsBacktrack(courses, 0, rooms, bestRooms);
    return bestRooms;
}

long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {
    const std::size_t n = courses.size();
    if (n == 0) {
        return 0;
    }

    long long bestEnrollments = 0;
    const std::size_t totalMasks = static_cast<std::size_t>(1) << n;

    for (std::size_t mask = 0; mask < totalMasks; ++mask) {
        std::vector<std::size_t> subset;
        long long sumEnrollments = 0;
        for (std::size_t i = 0; i < n; ++i) {
            if ((mask & (static_cast<std::size_t>(1) << i)) != 0) {
                subset.push_back(i);
                sumEnrollments += courses[i].enrollments;
            }
        }
        if (!subsetHasOverlap(courses, subset)) {
            bestEnrollments = std::max(bestEnrollments, sumEnrollments);
        }
    }

    return bestEnrollments;
}