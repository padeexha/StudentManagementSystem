# Student Management System (Console) — C++17

A small console-based Student Management System to support the CSP3341 Technical Report (Part B evidence).

## Features
- Student CRUD (create/list/update/delete)
- Course CRUD (create/list/update/delete) with capacity
- Enrol/unenrol students into courses (capacity check)
- Record grades for an enrolment
- Calculate GPA per student (simple average-to-4.0 scale)
- Reports: student transcript style output; course roster
- CSV persistence: `students.csv`, `courses.csv`, `enrollments.csv`

## Build (g++)
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o sms
./sms
```

## Files
- `include/` headers
- `src/` implementation
- `data/` CSV files (created on first save)

> Note: CSV is implemented with simple quoting for commas/quotes/newlines.
