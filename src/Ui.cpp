#include "Ui.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

Ui::Ui(DataStore& store) : store_(store) {}

static void clearCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string trimCopy(string s) {
    auto notSpace = [](unsigned char ch) { return !isspace(ch); };
    s.erase(s.begin(), find_if(s.begin(), s.end(), notSpace));
    s.erase(find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

int Ui::readInt(const string& prompt, int minVal, int maxVal) const {
    while (true) {
        cout << prompt;
        int v;
        if (cin >> v) {
            clearCin();
            if (v >= minVal && v <= maxVal) return v;
            cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
        } else {
            clearCin();
            cout << "Invalid number. Try again.\n";
        }
    }
}

string Ui::readString(const string& prompt) const {
    cout << prompt;
    string s;
    getline(cin, s);
    return trimCopy(s);
}

string Ui::readRequired(const string& prompt) const {
    while (true) {
        string s = readString(prompt);
        if (!s.empty()) return s;
        cout << "Value cannot be empty. Please try again.\n";
    }
}

bool Ui::confirm(const string& prompt) const {
    while (true) {
        string ans = readString(prompt + " (y/n): ");
        if (ans == "y" || ans == "Y" || ans == "yes" || ans == "Yes") return true;
        if (ans == "n" || ans == "N" || ans == "no" || ans == "No") return false;
        cout << "Please enter y or n.\n";
    }
}

void Ui::pause() const {
    cout << "Press Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

void Ui::showMainMenu() const {
    cout << "\n==== Student Management System (C++) ====\n"
              << "1. Students\n"
              << "2. Courses\n"
              << "3. Enrolments & Grades\n"
              << "4. Reports\n"
              << "5. Load/Save (CSV)\n"
              << "0. Exit\n";
}

void Ui::run() {
    while (true) {
        showMainMenu();
        int choice = readInt("Select: ", 0, 5);
        try {
            switch (choice) {
                case 1: menuStudents(); break;
                case 2: menuCourses(); break;
                case 3: menuEnrollments(); break;
                case 4: menuReports(); break;
                case 5: menuPersistence(); break;
                case 0: cout << "Goodbye!\n"; return;
            }
        } catch (const exception& ex) {
            cout << "ERROR: " << ex.what() << "\n";
            pause();
        }
    }
}

void Ui::menuStudents() {
    while (true) {
        cout << "\n-- Students --\n"
                  << "1. Add student\n"
                  << "2. List students\n"
                  << "3. Update student\n"
                  << "4. Delete student\n"
                  << "0. Back\n";
        int c = readInt("Select: ", 0, 4);
        if (c == 0) return;
        switch (c) {
            case 1: addStudent(); break;
            case 2: listStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
        }
    }
}

void Ui::addStudent() {
    cout << "\nAdd Student\n";
    auto id = readRequired("Student ID: ");
    auto fn = readRequired("First name: ");
    auto ln = readRequired("Last name: ");
    auto em = readRequired("Email: ");
    store_.addStudent(Student{id, fn, ln, em});
    cout << "Student added.\n";
    pause();
}

void Ui::listStudents() {
    auto students = store_.listStudents();
    cout << "\nStudents (" << students.size() << ")\n";
    cout << left << setw(10) << "ID"
              << setw(22) << "Name"
              << setw(30) << "Email" << "\n";
    cout << string(62, '-') << "\n";
    for (const auto& s : students) {
        cout << left << setw(10) << s.id
                  << setw(22) << s.fullName()
                  << setw(30) << s.email << "\n";
    }
    if (students.empty()) cout << "(No students found)\n";
    pause();
}

void Ui::updateStudent() {
    cout << "\nUpdate Student\n";
    auto id = readRequired("Student ID to update: ");
    const auto& old = store_.getStudent(id);
    cout << "Leave blank to keep current value.\n";
    auto fn = readString("First name (" + old.firstName + "): ");
    auto ln = readString("Last name (" + old.lastName + "): ");
    auto em = readString("Email (" + old.email + "): ");

    Student s = old;
    if (!fn.empty()) s.firstName = fn;
    if (!ln.empty()) s.lastName = ln;
    if (!em.empty()) s.email = em;

    store_.updateStudent(s);
    cout << "Student updated.\n";
    pause();
}

void Ui::deleteStudent() {
    cout << "\nDelete Student\n";
    auto id = readRequired("Student ID to delete: ");
    if (!confirm("Delete student " + id + " and related enrolments?")) return;
    store_.removeStudent(id);
    cout << "Student deleted (and related enrolments removed).\n";
    pause();
}

void Ui::menuCourses() {
    while (true) {
        cout << "\n-- Courses --\n"
                  << "1. Add course\n"
                  << "2. List courses\n"
                  << "3. Update course\n"
                  << "4. Delete course\n"
                  << "0. Back\n";
        int c = readInt("Select: ", 0, 4);
        if (c == 0) return;
        switch (c) {
            case 1: addCourse(); break;
            case 2: listCourses(); break;
            case 3: updateCourse(); break;
            case 4: deleteCourse(); break;
        }
    }
}

void Ui::addCourse() {
    cout << "\nAdd Course\n";
    auto code = readRequired("Course code: ");
    auto name = readRequired("Course name: ");
    int cap = readInt("Capacity (0 = unlimited): ", 0, 1000000);
    store_.addCourse(Course{code, name, cap});
    cout << "Course added.\n";
    pause();
}

void Ui::listCourses() {
    auto courses = store_.listCourses();
    cout << "\nCourses (" << courses.size() << ")\n";
    cout << left << setw(12) << "Code"
              << setw(35) << "Name"
              << setw(10) << "Capacity" << "\n";
    cout << string(57, '-') << "\n";
    for (const auto& c : courses) {
        cout << left << setw(12) << c.code
                  << setw(35) << c.name
                  << setw(10) << c.capacity << "\n";
    }
    if (courses.empty()) cout << "(No courses found)\n";
    pause();
}

void Ui::updateCourse() {
    cout << "\nUpdate Course\n";
    auto code = readRequired("Course code to update: ");
    const auto& old = store_.getCourse(code);
    cout << "Leave blank to keep current value.\n";
    auto name = readString("Name (" + old.name + "): ");
    auto capStr = readString("Capacity (" + to_string(old.capacity) + "): ");

    Course c = old;
    if (!name.empty()) c.name = name;
    if (!capStr.empty()) c.capacity = stoi(capStr);

    store_.updateCourse(c);
    cout << "Course updated.\n";
    pause();
}

void Ui::deleteCourse() {
    cout << "\nDelete Course\n";
    auto code = readRequired("Course code to delete: ");
    if (!confirm("Delete course " + code + " and related enrolments?")) return;
    store_.removeCourse(code);
    cout << "Course deleted (and related enrolments removed).\n";
    pause();
}

void Ui::menuEnrollments() {
    while (true) {
        cout << "\n-- Enrolments & Grades --\n"
                  << "1. Enrol student in course\n"
                  << "2. Unenrol student from course\n"
                  << "3. Set grade for enrolment\n"
                  << "0. Back\n";
        int c = readInt("Select: ", 0, 3);
        if (c == 0) return;
        switch (c) {
            case 1: enrolStudent(); break;
            case 2: unenrolStudent(); break;
            case 3: setGrade(); break;
        }
    }
}

void Ui::enrolStudent() {
    cout << "\nEnrol Student\n";
    auto sid = readRequired("Student ID: ");
    auto cc  = readRequired("Course code: ");
    store_.enrol(sid, cc);
    cout << "Enrolment created.\n";
    pause();
}

void Ui::unenrolStudent() {
    cout << "\nUnenrol Student\n";
    auto sid = readRequired("Student ID: ");
    auto cc  = readRequired("Course code: ");
    store_.unenrol(sid, cc);
    cout << "Enrolment removed.\n";
    pause();
}

void Ui::setGrade() {
    cout << "\nSet Grade\n";
    auto sid = readRequired("Student ID: ");
    auto cc  = readRequired("Course code: ");
    int g = readInt("Grade percent (0..100): ", 0, 100);
    store_.setGrade(sid, cc, static_cast<double>(g));
    cout << "Grade updated.\n";
    pause();
}

void Ui::menuReports() {
    while (true) {
        cout << "\n-- Reports --\n"
                  << "1. Student transcript\n"
                  << "2. Course roster\n"
                  << "0. Back\n";
        int c = readInt("Select: ", 0, 2);
        if (c == 0) return;
        switch (c) {
            case 1: reportStudentTranscript(); break;
            case 2: reportCourseRoster(); break;
        }
    }
}

void Ui::reportStudentTranscript() {
    auto sid = readRequired("Student ID: ");
    const auto& s = store_.getStudent(sid);
    auto ens = store_.enrollmentsForStudent(sid);

    cout << "\nTranscript: " << s.fullName() << " (" << s.id << ")\n";
    cout << "Email: " << s.email << "\n";
    cout << left << setw(12) << "Course"
              << setw(35) << "Name"
              << setw(12) << "Grade(%)" << "\n";
    cout << string(65, '-') << "\n";
    for (const auto& e : ens) {
        const auto& c = store_.getCourse(e.courseCode);
        cout << left << setw(12) << c.code
                  << setw(35) << c.name
                  << setw(12) << (e.gradePercent.has_value() ? to_string(*e.gradePercent) : "N/A")
                  << "\n";
    }
    if (ens.empty()) cout << "(No enrolments)\n";
    cout << "GPA (0.0 - 4.0): " << fixed << setprecision(2)
              << store_.calculateGpa(sid) << "\n";
    pause();
}

void Ui::reportCourseRoster() {
    auto cc = readRequired("Course code: ");
    const auto& c = store_.getCourse(cc);
    auto ens = store_.enrollmentsForCourse(cc);

    cout << "\nCourse roster: " << c.code << " - " << c.name << "\n";
    cout << "Capacity: " << c.capacity << "\n";
    cout << left << setw(10) << "Student"
              << setw(22) << "Name"
              << setw(28) << "Email"
              << setw(10) << "Grade" << "\n";
    cout << string(75, '-') << "\n";
    for (const auto& e : ens) {
        const auto& s = store_.getStudent(e.studentId);
        cout << left << setw(10) << s.id
                  << setw(22) << s.fullName()
                  << setw(28) << s.email
                  << setw(10) << (e.gradePercent.has_value() ? to_string(*e.gradePercent) : "N/A")
                  << "\n";
    }
    if (ens.empty()) cout << "(No enrolments)\n";
    pause();
}

void Ui::menuPersistence() {
    while (true) {
        cout << "\n-- Load/Save (CSV) --\n"
                  << "1. Load from ./data\n"
                  << "2. Save to ./data\n"
                  << "0. Back\n";
        int c = readInt("Select: ", 0, 2);
        if (c == 0) return;
        if (c == 1) {
            if (!confirm("Load from ./data (this replaces current in-memory data)?")) continue;
            store_.loadFromFolder("data");
            cout << "Loaded.\n";
            pause();
        } else if (c == 2) {
            store_.saveToFolder("data");
            cout << "Saved.\n";
            pause();
        }
    }
}
