#include "Course.h"

using namespace std;

Course::Course(string code_, string name_, int capacity_)
    : code(std::move(code_)), name(std::move(name_)), capacity(capacity_) {}
