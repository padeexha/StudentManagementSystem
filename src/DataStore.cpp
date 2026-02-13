#include "DataStore.h"
#include "Csv.h"
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <algorithm>

using namespace std;

static void ensureFolder(const string& folder) {
    filesystem::create_directories(folder);
}

void DataStore::addStudent(const Student& s) {
    if (s.id.empty()) throw invalid_argument("Student ID cannot be empty.");
    if (students_.count(s.id)) throw runtime_error("Student already exists: " + s.id);
    students_.emplace(s.id, s);
}

void DataStore::updateStudent(const Student& s) {
    if (!students_.count(s.id)) throw runtime_error("Student not found: " + s.id);
    students_[s.id] = s;
}

void DataStore::removeStudent(const string& studentId) {
    if (!students_.erase(studentId)) throw runtime_error("Student not found: " + studentId);

    for (auto it = enrollments_.begin(); it != enrollments_.end(); ) {
        if (it->second.studentId == studentId) it = enrollments_.erase(it);
        else ++it;
    }
}

bool DataStore::hasStudent(const string& studentId) const {
    return students_.count(studentId) > 0;
}

const Student& DataStore::getStudent(const string& studentId) const {
    auto it = students_.find(studentId);
    if (it == students_.end()) throw runtime_error("Student not found: " + studentId);
    return it->second;
}

vector<Student> DataStore::listStudents() const {
    vector<Student> out;
    out.reserve(students_.size());
    for (const auto& kv : students_) out.push_back(kv.second);
    sort(out.begin(), out.end(), [](const Student& a, const Student& b){ return a.id < b.id; });
    return out;
}

void DataStore::addCourse(const Course& c) {
    if (c.code.empty()) throw invalid_argument("Course code cannot be empty.");
    if (courses_.count(c.code)) throw runtime_error("Course already exists: " + c.code);
    if (c.capacity < 0) throw invalid_argument("Capacity cannot be negative.");
    courses_.emplace(c.code, c);
}

void DataStore::updateCourse(const Course& c) {
    if (!courses_.count(c.code)) throw runtime_error("Course not found: " + c.code);
    if (c.capacity < 0) throw invalid_argument("Capacity cannot be negative.");
    courses_[c.code] = c;
}

void DataStore::removeCourse(const string& courseCode) {
    if (!courses_.erase(courseCode)) throw runtime_error("Course not found: " + courseCode);

    for (auto it = enrollments_.begin(); it != enrollments_.end(); ) {
        if (it->second.courseCode == courseCode) it = enrollments_.erase(it);
        else ++it;
    }
}

bool DataStore::hasCourse(const string& courseCode) const {
    return courses_.count(courseCode) > 0;
}

const Course& DataStore::getCourse(const string& courseCode) const {
    auto it = courses_.find(courseCode);
    if (it == courses_.end()) throw runtime_error("Course not found: " + courseCode);
    return it->second;
}

vector<Course> DataStore::listCourses() const {
    vector<Course> out;
    out.reserve(courses_.size());
    for (const auto& kv : courses_) out.push_back(kv.second);
    sort(out.begin(), out.end(), [](const Course& a, const Course& b){ return a.code < b.code; });
    return out;
}

int DataStore::currentCourseCount(const string& courseCode) const {
    int count = 0;
    for (const auto& kv : enrollments_) {
        if (kv.second.courseCode == courseCode) ++count;
    }
    return count;
}

void DataStore::enrol(const string& studentId, const string& courseCode) {
    if (!hasStudent(studentId)) throw runtime_error("Cannot enrol: student not found: " + studentId);
    if (!hasCourse(courseCode)) throw runtime_error("Cannot enrol: course not found: " + courseCode);

    auto k = Enrollment::key(studentId, courseCode);
    if (enrollments_.count(k)) throw runtime_error("Student already enrolled in course.");

    const auto& course = getCourse(courseCode);
    int used = currentCourseCount(courseCode);
    if (course.capacity > 0 && used >= course.capacity) {
        throw runtime_error("Course is full. Capacity: " + to_string(course.capacity));
    }

    enrollments_.emplace(k, Enrollment(studentId, courseCode));
}

void DataStore::unenrol(const string& studentId, const string& courseCode) {
    auto k = Enrollment::key(studentId, courseCode);
    if (!enrollments_.erase(k)) throw runtime_error("Enrollment not found.");
}

bool DataStore::isEnrolled(const string& studentId, const string& courseCode) const {
    return enrollments_.count(Enrollment::key(studentId, courseCode)) > 0;
}

vector<Enrollment> DataStore::listEnrollments() const {
    vector<Enrollment> out;
    out.reserve(enrollments_.size());
    for (const auto& kv : enrollments_) out.push_back(kv.second);
    sort(out.begin(), out.end(), [](const Enrollment& a, const Enrollment& b){
        if (a.studentId != b.studentId) return a.studentId < b.studentId;
        return a.courseCode < b.courseCode;
    });
    return out;
}

vector<Enrollment> DataStore::enrollmentsForStudent(const string& studentId) const {
    vector<Enrollment> out;
    for (const auto& kv : enrollments_) {
        if (kv.second.studentId == studentId) out.push_back(kv.second);
    }
    sort(out.begin(), out.end(), [](const Enrollment& a, const Enrollment& b){ return a.courseCode < b.courseCode; });
    return out;
}

vector<Enrollment> DataStore::enrollmentsForCourse(const string& courseCode) const {
    vector<Enrollment> out;
    for (const auto& kv : enrollments_) {
        if (kv.second.courseCode == courseCode) out.push_back(kv.second);
    }
    sort(out.begin(), out.end(), [](const Enrollment& a, const Enrollment& b){ return a.studentId < b.studentId; });
    return out;
}

void DataStore::setGrade(const string& studentId, const string& courseCode, double gradePercent) {
    if (gradePercent < 0.0 || gradePercent > 100.0) throw invalid_argument("Grade must be in range 0..100.");
    auto k = Enrollment::key(studentId, courseCode);
    auto it = enrollments_.find(k);
    if (it == enrollments_.end()) throw runtime_error("Enrollment not found.");
    it->second.gradePercent = gradePercent;
}

double DataStore::percentToGpaPoint(double p) {
    if (p >= 85.0) return 4.0;
    if (p >= 75.0) return 3.0;
    if (p >= 65.0) return 2.0;
    if (p >= 50.0) return 1.0;
    return 0.0;
}

double DataStore::calculateGpa(const string& studentId) const {
    if (!hasStudent(studentId)) throw runtime_error("Student not found: " + studentId);

    auto ens = enrollmentsForStudent(studentId);
    double sum = 0.0;
    int count = 0;
    for (const auto& e : ens) {
        if (e.gradePercent.has_value()) {
            sum += percentToGpaPoint(*e.gradePercent);
            ++count;
        }
    }
    if (count == 0) return 0.0;
    return sum / count;
}

void DataStore::loadFromFolder(const string& folder) {
    students_.clear();
    courses_.clear();
    enrollments_.clear();

    filesystem::path fp(folder);
    auto studentsFile = (fp / "students.csv").string();
    auto coursesFile  = (fp / "courses.csv").string();
    auto enrollFile   = (fp / "enrollments.csv").string();

    // Students
    {
        ifstream in(studentsFile);
        if (in.good()) {
            string line;
            bool first = true;
            while (getline(in, line)) {
                if (first) { first = false; continue; }
                if (line.empty()) continue;
                auto f = csv::parseLine(line);
                if (f.size() < 4) continue;
                students_[f[0]] = Student{f[0], f[1], f[2], f[3]};
            }
        }
    }

    // Courses
    {
        ifstream in(coursesFile);
        if (in.good()) {
            string line;
            bool first = true;
            while (getline(in, line)) {
                if (first) { first = false; continue; }
                if (line.empty()) continue;
                auto f = csv::parseLine(line);
                if (f.size() < 3) continue;
                courses_[f[0]] = Course{f[0], f[1], stoi(f[2])};
            }
        }
    }

    // Enrollments
    {
        ifstream in(enrollFile);
        if (in.good()) {
            string line;
            bool first = true;
            while (getline(in, line)) {
                if (first) { first = false; continue; }
                if (line.empty()) continue;
                auto f = csv::parseLine(line);
                if (f.size() < 3) continue;
                Enrollment e{f[0], f[1]};
                if (!f[2].empty()) e.gradePercent = stod(f[2]);
                enrollments_[Enrollment::key(e.studentId, e.courseCode)] = e;
            }
        }
    }
}

void DataStore::saveToFolder(const string& folder) const {
    ensureFolder(folder);
    filesystem::path fp(folder);

    // Students
    {
        ofstream out((fp / "students.csv").string());
        if (!out) throw runtime_error("Cannot write students.csv");
        out << "id,firstName,lastName,email\n";
        for (const auto& s : listStudents()) {
            out << csv::joinLine({s.id, s.firstName, s.lastName, s.email}) << "\n";
        }
    }

    // Courses
    {
        ofstream out((fp / "courses.csv").string());
        if (!out) throw runtime_error("Cannot write courses.csv");
        out << "code,name,capacity\n";
        for (const auto& c : listCourses()) {
            out << csv::joinLine({c.code, c.name, to_string(c.capacity)}) << "\n";
        }
    }

    // Enrollments
    {
        ofstream out((fp / "enrollments.csv").string());
        if (!out) throw runtime_error("Cannot write enrollments.csv");
        out << "studentId,courseCode,gradePercent\n";
        for (const auto& e : listEnrollments()) {
            out << csv::joinLine({
                e.studentId,
                e.courseCode,
                e.gradePercent.has_value() ? to_string(*e.gradePercent) : ""
            }) << "\n";
        }
    }
}
