#include "Csv.h"
#include <sstream>

using namespace std;

namespace csv {

static bool needsQuotes(const string& s) {
    for (char ch : s) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') return true;
    }
    return false;
}

string encodeField(const string& s) {
    if (!needsQuotes(s)) return s;

    string out;
    out.reserve(s.size() + 2);
    out.push_back('"');
    for (char ch : s) {
        if (ch == '"') out += "\"\"";
        else out.push_back(ch);
    }
    out.push_back('"');
    return out;
}

vector<string> parseLine(const string& line) {
    vector<string> fields;
    string cur;
    bool inQuotes = false;

    size_t n = line.size();
    if (n > 0 && line[n - 1] == '\r') --n; // handle CRLF line endings
    for (size_t i = 0; i < n; ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur.push_back('"');
                    ++i; // consume escaped quote
                } else {
                    inQuotes = false;
                }
            } else {
                cur.push_back(ch);
            }
        } else {
            if (ch == ',') {
                fields.push_back(cur);
                cur.clear();
            } else if (ch == '"') {
                inQuotes = true;
            } else {
                cur.push_back(ch);
            }
        }
    }
    fields.push_back(cur);
    return fields;
}

string joinLine(const vector<string>& fields) {
    ostringstream oss;
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i) oss << ",";
        oss << encodeField(fields[i]);
    }
    return oss.str();
}

} // namespace csv
