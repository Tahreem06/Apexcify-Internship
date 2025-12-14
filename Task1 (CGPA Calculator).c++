#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
    int numCourses;
    cout << "Enter number of courses: ";
    cin >> numCourses;

    vector<double> grades(numCourses);
    vector<int> credits(numCourses);

    double totalGradePoints = 0.0;
    int totalCredits = 0;

    // Input course data
    for (int i = 0; i < numCourses; i++) {
        cout << "\nCourse " << i + 1 << endl;
        cout << "Enter grade (e.g. 4.0, 3.5): ";
        cin >> grades[i];
        cout << "Enter credit hours: ";
        cin >> credits[i];

        totalGradePoints += grades[i] * credits[i];
        totalCredits += credits[i];
    }

    // Calculate GPA / CGPA
    double cgpa = totalGradePoints / totalCredits;

    // Display results
    cout << "\n------------------------------\n";
    cout << "Course Details:\n";
    cout << "------------------------------\n";

    for (int i = 0; i < numCourses; i++) {
        cout << "Course " << i + 1
             << " | Grade: " << grades[i]
             << " | Credits: " << credits[i] << endl;
    }

    cout << "\nTotal Credits: " << totalCredits << endl;
    cout << "Final CGPA: " << fixed << setprecision(2) << cgpa << endl;

    return 0;
}