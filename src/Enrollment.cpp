#include "Enrollment.h"

using namespace std;

Enrollment::Enrollment(string studentId_, string courseCode_)
    : studentId(std::move(studentId_)), courseCode(std::move(courseCode_)) {}

string Enrollment::key(const string& sid, const string& ccode) {
    return sid + "::" + ccode;
}
