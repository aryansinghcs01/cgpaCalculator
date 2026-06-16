#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;
struct Course {
    int id;
    double credits;
    double grade;
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    int numSemesters;
    
    cout << "====================================\n";
    cout << "          CGPA CALCULATOR           \n";
    cout << "====================================\n\n";

    cout << "Enter the number of semesters: ";
    while (!(cin >> numSemesters) || numSemesters <= 0) {
        cout << "Invalid input. Please enter a valid number of semesters: ";
        clearInput();
    }

    double totalOverallCredits = 0;
    double totalOverallGradePoints = 0;

    for (int i = 1; i <= numSemesters; ++i) {
        cout << "\n------------------------------------\n";
        cout << "            SEMESTER " << i << "             \n";
        cout << "------------------------------------\n";
        
        int numCourses;
        cout << "Enter the number of courses for Semester " << i << ": ";
        while (!(cin >> numCourses) || numCourses <= 0) {
            cout << "Invalid input. Please enter a valid number of courses: ";
            clearInput();
        }

        double semesterCredits = 0;
        double semesterGradePoints = 0;
        vector<Course> courses;

        for (int j = 1; j <= numCourses; ++j) {
            Course currentCourse;
            currentCourse.id = j;
            
            cout << "\n  [Course " << j << "]\n";
            cout << "  Credit hours: ";
            while (!(cin >> currentCourse.credits) || currentCourse.credits < 0) {
                cout << "  Invalid input. Enter positive credit hours: ";
                clearInput();
            }

            cout << "  Grade (numeric point value, e.g., 4.0, 3.5): ";
            while (!(cin >> currentCourse.grade) || currentCourse.grade < 0.0 || currentCourse.grade > 10.0) {
                cout << "  Invalid input. Enter a valid numeric grade: ";
                clearInput();
            }

            semesterCredits += currentCourse.credits;
            semesterGradePoints += (currentCourse.grade * currentCourse.credits);

            courses.push_back(currentCourse);
        }

        double sgpa = (semesterCredits > 0) ? (semesterGradePoints / semesterCredits) : 0.0;
        
        cout << "\n  --- Semester " << i << " Summary ---\n";
        cout << "  Individual Course Grades:\n";
        for (const auto& c : courses) {
            cout << "  Course " << c.id << ": " << fixed << setprecision(1) << c.grade 
                 << " (Credits: " << c.credits << ")\n";
        }  
        cout << "  \n  Semester " << i << " GPA: " << fixed << setprecision(2) << sgpa << "\n";

        totalOverallCredits += semesterCredits;
        totalOverallGradePoints += semesterGradePoints;
    }

    double cgpa = (totalOverallCredits > 0) ? (totalOverallGradePoints / totalOverallCredits) : 0.0;
    
    cout << "\n====================================\n";
    cout << " FINAL OVERALL CGPA: " << fixed << setprecision(2) << cgpa << "\n";
    cout << "====================================\n";

    return 0;
}