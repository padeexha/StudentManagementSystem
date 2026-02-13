#pragma once
#include <string>
#include <vector>

using namespace std;

namespace csv {

// Encode one field with CSV quoting rules (commas, quotes, newlines).
string encodeField(const string& s);

// Parse a CSV line into fields (supports quoted fields).
vector<string> parseLine(const string& line);

// Join fields into a CSV line.
string joinLine(const vector<string>& fields);

} // namespace csv
