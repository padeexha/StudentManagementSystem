#pragma once
#include "Student.h"
#include "Course.h"
#include "Enrollment.h"
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

class DataStore {
public:
    // CRUD - Students
    void addStudent(const Student& s);
    void updateStudent(const Student& s);
    void removeStudent(const string& studentId);
    bool hasStudent(const string& studentId) const;
    const Student& getStudent(const string& studentId) const;
    vector<Student> listStudents() const;

    // CRUD - Courses
    void addCourse(const Course& c);
    void updateCourse(const Course& c);
    void removeCourse(const string& courseCode);
    bool hasCourse(const string& courseCode) const;
    const Course& getCourse(const string& courseCode) const;
    vector<Course> listCourses() const;

    // Enrolments / Grades
    void enrol(const string& studentId, const string& courseCode);
    void unenrol(const string& studentId, const string& courseCode);
    bool isEnrolled(const string& studentId, const string& courseCode) const;
    vector<Enrollment> listEnrollments() const;
    vector<Enrollment> enrollmentsForStudent(const string& studentId) const;
    vector<Enrollment> enrollmentsForCourse(const string& courseCode) const;

    void setGrade(const string& studentId, const string& courseCode, double gradePercent);

    // GPA (simple)
    double calculateGpa(const string& studentId) const;

    // Persistence
    void loadFromFolder(const string& folder);
    void saveToFolder(const string& folder) const;

private:
    unordered_map<string, Student> students_;
    unordered_map<string, Course> courses_;
    unordered_map<string, Enrollment> enrollments_; // key: studentId::courseCode

    int currentCourseCount(const string& courseCode) const;
    static double percentToGpaPoint(double percent);
};
