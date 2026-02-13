#pragma once
#include <string>
#include <optional>

using namespace std;

struct Enrollment {
    string studentId;
    string courseCode;

    // Grade stored as percentage 0..100 (optional if not yet graded)
    optional<double> gradePercent;

    Enrollment() = default;
    Enrollment(string studentId_, string courseCode_);

    static string key(const string& studentId, const string& courseCode);
};
