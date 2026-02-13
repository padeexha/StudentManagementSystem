#pragma once
#include <string>

using namespace std;

struct Student {
    string id;        // e.g., "S001"
    string firstName;
    string lastName;
    string email;

    Student() = default;
    Student(string id_, string first_, string last_, string email_);

    string fullName() const;
};
