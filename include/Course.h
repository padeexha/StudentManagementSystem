#pragma once
#include <string>

using namespace std;

struct Course {
    string code;      // e.g., "CSP3341"
    string name;
    int capacity = 0;

    Course() = default;
    Course(string code_, string name_, int capacity_);
};
