#pragma once
#include "DataStore.h"
#include <string>

using namespace std;

class Ui {
public:
    explicit Ui(DataStore& store);
    void run();

private:
    DataStore& store_;

    void showMainMenu() const;
    int readInt(const string& prompt, int minVal, int maxVal) const;
    string readString(const string& prompt) const;
    string readRequired(const string& prompt) const;
    bool confirm(const string& prompt) const;
    void pause() const;

    void menuStudents();
    void menuCourses();
    void menuEnrollments();
    void menuReports();
    void menuPersistence();

    void addStudent();
    void listStudents();
    void updateStudent();
    void deleteStudent();

    void addCourse();
    void listCourses();
    void updateCourse();
    void deleteCourse();

    void enrolStudent();
    void unenrolStudent();
    void setGrade();

    void reportStudentTranscript();
    void reportCourseRoster();
};
