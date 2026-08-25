#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Structure to store course information
struct Course {
    string name;
    float creditHours;
    float gradePoint;
};

// Function to convert letter grades into grade points
float convertGradeToPoint(string grade) {
    if (grade == "A+" || grade == "a+") return 4.0;
    if (grade == "A"  || grade == "a")  return 4.0;
    if (grade == "A-" || grade == "a-") return 3.7;
    if (grade == "B+" || grade == "b+") return 3.3;
    if (grade == "B"  || grade == "b")  return 3.0;
    if (grade == "B-" || grade == "b-") return 2.7;
    if (grade == "C+" || grade == "c+") return 2.3;
    if (grade == "C"  || grade == "c")  return 2.0;
    if (grade == "D"  || grade == "d")  return 1.0;
    return 0.0; // Fail or invalid grade
}

int main() {
    int totalCourses;

    cout << "========================================" << endl;
    cout << "       CodeAlpha CGPA Calculator        " << endl;
    cout << "========================================" << endl;

    cout << "Enter the number of courses taken: ";
    cin >> totalCourses;

    vector<Course> courses(totalCourses);
    float totalCreditHours = 0;
    float totalGradePoints = 0;

    // Input details for each course
    for (int i = 0; i < totalCourses; ++i) {
        cout << "\n--- Course " << i + 1 << " Details ---" << endl;
        cout << "Enter Course Name: ";
        cin >> courses[i].name;

        cout << "Enter Credit Hours: ";
        cin >> courses[i].creditHours;

        string gradeStr;
        cout << "Enter Grade (e.g., A+, A, B, C, D, F): ";
        cin >> gradeStr;

        courses[i].gradePoint = convertGradeToPoint(gradeStr);

        totalCreditHours += courses[i].creditHours;
        totalGradePoints += (courses[i].gradePoint * courses[i].creditHours);
    }

    // Calculate CGPA
    float cgpa = (totalCreditHours > 0) ? (totalGradePoints / totalCreditHours) : 0.0;

    // Display academic summary
    cout << "\n========================================" << endl;
    cout << "             ACADEMIC SUMMARY           " << endl;
    cout << "========================================" << endl;
    cout << left << setw(15) << "Course" 
         << setw(15) << "Credit Hours" 
         << setw(15) << "Grade Point" << endl;
    cout << "----------------------------------------" << endl;

    for (const auto& course : courses) {
        cout << left << setw(15) << course.name 
             << setw(15) << course.creditHours 
             << setw(15) << course.gradePoint << endl;
    }

    cout << "----------------------------------------" << endl;
    cout << "Total Credit Hours: " << totalCreditHours << endl;
    cout << "Total Grade Points: " << totalGradePoints << endl;
    cout << fixed << setprecision(2);
    cout << "Final CGPA: " << cgpa << " / 4.00" << endl;
    cout << "========================================" << endl;

    return 0;
}