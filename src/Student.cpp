#include "Student.h"

using namespace std;

Student::Student(string id_, string first_, string last_, string email_)
    : id(std::move(id_)), firstName(std::move(first_)), lastName(std::move(last_)), email(std::move(email_)) {}

string Student::fullName() const {
    return firstName + " " + lastName;
}
