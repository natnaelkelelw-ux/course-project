#include <iostream>
#include <string>
#include <vector>

#include "Algorithms.h"

namespace {

    long long totalEnrollments(const std::vector<Course>& courses) {
        long long sum = 0;
        for (const Course& course : courses) {
            sum += course.enrollments;
        }
        return sum;
    }

    void printCourseLine(const Course& course) {
        std::cout << course.id << ' '
            << course.start << ' '
            << course.finish << ' '
            << course.enrollments << '\n';
    }

}  // namespace

int main() {
    std::size_t n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Course> originalCourses;
    originalCourses.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        Course course;
        std::cin >> course.id >> course.start >> course.finish >> course.enrollments;
        originalCourses.push_back(course);
    }

    std::vector<Course> sortedByFinish = originalCourses;
    mergeSort(sortedByFinish);

    std::vector<Course> countSelected = selectCourses(sortedByFinish);
    std::vector<std::vector<Course>> roomsAllocated = allocateClassrooms(originalCourses);
    std::vector<Course> enrollmentsSelected = selectCoursesDP(sortedByFinish);

    std::cout << "COUNT\n";
    std::cout << countSelected.size() << ' ' << totalEnrollments(countSelected) << '\n';
    for (const Course& course : countSelected) {
        printCourseLine(course);
    }

    std::cout << "ROOMS\n";
    std::cout << roomsAllocated.size() << '\n';
    for (std::size_t r = 0; r < roomsAllocated.size(); ++r) {5
        for (const Course& course : roomsAllocated[r]) {
            std::cout << (r + 1) << ' ';
            printCourseLine(course);
        }
    }

    std::cout << "ENROLLMENTS\n";
    std::cout << enrollmentsSelected.size() << ' ' << totalEnrollments(enrollmentsSelected) << '\n';
    for (const Course& course : enrollmentsSelected) {
        printCourseLine(course);
    }

    return 0;
}