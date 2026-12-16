
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <deque>
#include <algorithm>
#include <iterator>
#include <iomanip>
#include <chrono>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <utility>

#include "Person.h"
#include "FileGenerator.h"

using namespace std;

// Passing grade threshold
constexpr double PASS_MARK = 5.0;


// --------------------------------------------------
// Read student data from file
// --------------------------------------------------

template <typename Container>
void readStudents(const string& filename, Container& students) {

    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Error: Could not open file " + filename);
    }

    string line;

    getline(file, line); // Skip header

    while (getline(file, line)) {

        stringstream ss(line);

        string name, surname;

        if (!(ss >> name >> surname)) {
            continue;
        }

        int grade;
        vector<int> homeworkGrades;

        while (ss >> grade) {
            homeworkGrades.push_back(grade);
        }

        if (!homeworkGrades.empty()) {

            // The last grade is the exam grade.
            int exam = homeworkGrades.back();
            homeworkGrades.pop_back();

            students.emplace_back(
                name,
                surname,
                homeworkGrades,
                exam
            );
        }
    }

    if (file.bad()) {
        throw runtime_error("Error while reading file " + filename);
    }
}


// --------------------------------------------------
// Sort students according to container type
// --------------------------------------------------

template <typename Container>
void sortStudents(Container& students) {

    if constexpr (is_same_v<Container, list<Person>>) {

        // std::sort does not support std::list.
        students.sort(
            [](const Person& a, const Person& b) {
                return a.getFinalAvg() < b.getFinalAvg();
            }
        );

    } else {

        // Vector and Deque support std::sort.
        std::sort(
            students.begin(),
            students.end(),
            [](const Person& a, const Person& b) {
                return a.getFinalAvg() < b.getFinalAvg();
            }
        );
    }
}


// --------------------------------------------------
// Strategy 1
// Copy students into two new containers.
// Original Students container remains unchanged.
// --------------------------------------------------

template <typename Container>
void strategy1(
    const Container& students,
    Container& failedStudents,
    Container& passedStudents
) {

    // Copy failed students.
    std::copy_if(
        students.begin(),
        students.end(),
        std::back_inserter(failedStudents),
        [](const Person& student) {
            return student.getFinalAvg() < PASS_MARK;
        }
    );

    // Copy passed students.
    std::copy_if(
        students.begin(),
        students.end(),
        std::back_inserter(passedStudents),
        [](const Person& student) {
            return student.getFinalAvg() >= PASS_MARK;
        }
    );
}


// --------------------------------------------------
// Strategy 2
// Passed students remain in original Students.
// Failed students are moved into a new container.
// --------------------------------------------------

template <typename Container>
void strategy2(
    Container& students,
    Container& failedStudents
) {

    // Put passed students first while preserving their order.
    auto boundary = std::stable_partition(
        students.begin(),
        students.end(),
        [](const Person& student) {
            return student.getFinalAvg() >= PASS_MARK;
        }
    );

    // Move failed students into the new container.
    std::move(
        boundary,
        students.end(),
        std::back_inserter(failedStudents)
    );

    // Remove failed students from the original container.
    students.erase(boundary, students.end());
}


// --------------------------------------------------
// Write student data to output files
// --------------------------------------------------

template <typename FailedContainer, typename PassedContainer>
void writeStudents(
    const FailedContainer& failedStudents,
    const PassedContainer& passedStudents
) {

    ofstream failFile("failed_students.txt");
    ofstream passFile("passed_students.txt");

    if (!failFile.is_open() || !passFile.is_open()) {
        throw runtime_error("Error: Could not create output files.");
    }

    failFile << fixed << setprecision(2);
    passFile << fixed << setprecision(2);

    // Write failed students.
    for (const auto& student : failedStudents) {

        failFile << student.getName() << " "
                 << student.getSurname() << " "
                 << student.getFinalAvg() << "\n";
    }

    // Write passed students.
    for (const auto& student : passedStudents) {

        passFile << student.getName() << " "
                 << student.getSurname() << " "
                 << student.getFinalAvg() << "\n";
    }

    if (!failFile || !passFile) {
        throw runtime_error("Error while writing output files.");
    }
}


// --------------------------------------------------
// Performance analysis
// --------------------------------------------------

template <typename Container>
void processStudents(
    const string& filename,
    const string& containerName,
    int strategy
) {

    using Clock = chrono::steady_clock;

    auto startTotal = Clock::now();

    Container students;
    Container failedStudents;
    Container passedStudents;

    // 1. Read student data.
    auto startRead = Clock::now();

    readStudents(filename, students);

    auto endRead = Clock::now();

    const size_t totalStudents = students.size();

    // 2. Sort students.
    auto startSort = Clock::now();

    sortStudents(students);

    auto endSort = Clock::now();

    // 3. Categorize students.
    auto startSplit = Clock::now();

    if (strategy == 1) {

        strategy1(
            students,
            failedStudents,
            passedStudents
        );

    } else {

        strategy2(
            students,
            failedStudents
        );
    }

    auto endSplit = Clock::now();

    // 4. Write output files.
    auto startWrite = Clock::now();

    if (strategy == 1) {

        writeStudents(
            failedStudents,
            passedStudents
        );

    } else {

        // Passed students remain in the original container.
        // Failed students have been moved into failedStudents.
        writeStudents(
            failedStudents,
            students
        );
    }

    auto endWrite = Clock::now();

    auto endTotal = Clock::now();

    // 5. Calculate results.
    const size_t failedCount = failedStudents.size();

    const size_t passedCount =
        (strategy == 1)
        ? passedStudents.size()
        : students.size();

    // 6. Display performance results.
    cout << "\n====================================\n";
    cout << "       PERFORMANCE RESULTS\n";
    cout << "====================================\n";

    cout << "Container: " << containerName << "\n";
    cout << "Strategy: " << strategy << "\n";
    cout << "Dataset: " << filename << "\n";

    cout << "Total students: " << totalStudents << "\n";
    cout << "Failed students: " << failedCount << "\n";
    cout << "Passed students: " << passedCount << "\n";

    cout << fixed << setprecision(7);

    cout << "\nData Read Time:  "
         << chrono::duration<double>(endRead - startRead).count()
         << " seconds\n";

    cout << "Data Sort Time:  "
         << chrono::duration<double>(endSort - startSort).count()
         << " seconds\n";

    cout << "Data Split Time: "
         << chrono::duration<double>(endSplit - startSplit).count()
         << " seconds\n";

    cout << "Data Write Time: "
         << chrono::duration<double>(endWrite - startWrite).count()
         << " seconds\n";

    cout << "Total Execution: "
         << chrono::duration<double>(endTotal - startTotal).count()
         << " seconds\n";

    cout << "====================================\n";

    cout << "\nResults saved to:\n";
    cout << "failed_students.txt\n";
    cout << "passed_students.txt\n";
}


// --------------------------------------------------
// Main program
// --------------------------------------------------

int main() {

    try {

        int containerChoice;
        int strategyChoice;
        int datasetChoice;

        string filename;
        string containerName;

        cout << "\n====================================\n";
        cout << "      STUDENT GRADE CALCULATOR\n";
        cout << "====================================\n";

        // Container selection.
        cout << "\nChoose container:\n";
        cout << "1. Vector\n";
        cout << "2. List\n";
        cout << "3. Deque\n";

        cout << "\nYour choice: ";

        if (!(cin >> containerChoice) ||
            containerChoice < 1 ||
            containerChoice > 3) {

            throw runtime_error("Invalid container selection.");
        }

        // Strategy selection.
        cout << "\nChoose categorization strategy:\n";
        cout << "1. Strategy 1 - Copy students\n";
        cout << "2. Strategy 2 - Move failed students\n";

        cout << "\nYour choice: ";

        if (!(cin >> strategyChoice) ||
            strategyChoice < 1 ||
            strategyChoice > 2) {

            throw runtime_error("Invalid strategy selection.");
        }

        // Dataset selection.
        cout << "\nChoose dataset:\n";
        cout << "1. 10,000 students\n";
        cout << "2. 100,000 students\n";
        cout << "3. 1,000,000 students\n";
        cout << "4. Enter filename manually\n";

        cout << "\nYour choice: ";

        if (!(cin >> datasetChoice) ||
            datasetChoice < 1 ||
            datasetChoice > 4) {

            throw runtime_error("Invalid dataset selection.");
        }

        switch (datasetChoice) {

            case 1:
                filename = "students10000.txt";
                break;

            case 2:
                filename = "students100000.txt";
                break;

            case 3:
                filename = "students1000000.txt";
                break;

            case 4:
                cout << "Enter filename: ";
                cin >> filename;
                break;
        }

        cout << "\nStarting performance analysis...\n";

        // Execute selected container.
        switch (containerChoice) {

            case 1:

                containerName = "std::vector";

                processStudents<vector<Person>>(
                    filename,
                    containerName,
                    strategyChoice
                );

                break;

            case 2:

                containerName = "std::list";

                processStudents<list<Person>>(
                    filename,
                    containerName,
                    strategyChoice
                );

                break;

            case 3:

                containerName = "std::deque";

                processStudents<deque<Person>>(
                    filename,
                    containerName,
                    strategyChoice
                );

                break;
        }

    } catch (const exception& e) {

        cerr << "\nException caught: " << e.what() << "\n";

        return 1;
    }

    return 0;
}
