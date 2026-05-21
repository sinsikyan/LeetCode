// find_missing_notes.cpp
// Compile with: g++ -std=c++17 -O2 find_missing_notes.cpp -o find_missing_notes
// Usage: ./find_missing_notes [code_root] [notes_dir]
// Defaults: code_root = "../"  notes_dir = "/home/sin/MEGA/Obsidian Vaults/Obsidian/MISC/Notes"

#include <filesystem>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <string>
#include <regex>
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;
using namespace std;

static string format4(int n) {
    ostringstream oss;
    oss << setw(4) << setfill('0') << n;
    return oss.str();
}

// Extract first 1-4 digit sequence from a filename (e.g., "0002.cpp" -> 2)
static bool extract_number_from_filename(const string& name, int& out) {
    // find a sequence of 1 to 4 digits
    static const regex r(R"((\d{1,4}))");
    smatch m;
    if (regex_search(name, m, r)) {
        try {
            out = stoi(m.str(1));
            return true;
        } catch (...) { return false; }
    }
    return false;
}

// Extract number from note filename/title like "LC 0002 Two Sum" (case-insensitive)
static bool extract_number_from_note(const string& name, int& out) {
    // Convert to uppercase for robust matching
    string s = name;
    transform(s.begin(), s.end(), s.begin(), ::toupper);

    // Look for "LC" followed by optional non-digits then 1-4 digits
    static const regex r(R"(LC\D*0*(\d{1,4}))");
    smatch m;
    if (regex_search(s, m, r)) {
        try {
            out = stoi(m.str(1));
            return true;
        } catch (...) { return false; }
    }

    // Fallback: any 1-4 digit sequence in the note filename
    return extract_number_from_filename(s, out);
}

int main(int argc, char** argv) {
    string code_root = "../";
    string notes_dir = "/home/sin/MEGA/Obsidian Vaults/Obsidian/MISC/Notes";

    if (argc >= 2) code_root = argv[1];
    if (argc >= 3) notes_dir = argv[2];

    unordered_set<int> solved;
    unordered_set<int> noted;

    // Optional exclusions for top-level folders (same as your original)
    unordered_set<string> exclude = {".vscode", "include", ".git", "build", "tools"};

    try {
        // Iterate top-level folders in code_root
        for (const auto& entry : fs::directory_iterator(code_root)) {
            error_code ec;
            auto status = entry.symlink_status(ec);
            if (ec) continue;
            if (!fs::is_directory(status)) continue;

            string folderName = entry.path().filename().string();
            if (exclude.find(folderName) != exclude.end()) continue;

            // Iterate files inside each folder (non-recursive)
            for (const auto& file : fs::directory_iterator(entry.path())) {
                if (fs::is_directory(file.status())) continue;
                string fname = file.path().filename().string();
                int num;
                if (extract_number_from_filename(fname, num)) {
                    solved.insert(num);
                }
            }
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Error scanning code root '" << code_root << "': " << e.what() << '\n';
        return 1;
    }

    try {
        // Iterate notes directory (non-recursive)
        for (const auto& entry : fs::directory_iterator(notes_dir)) {
            // consider files only
            if (fs::is_directory(entry.status())) continue;
            string fname = entry.path().filename().string();
            int num;
            if (extract_number_from_note(fname, num)) {
                noted.insert(num);
            }
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Error scanning notes dir '" << notes_dir << "': " << e.what() << '\n';
        return 1;
    }

    // Build list of solved numbers that are missing notes
    vector<int> missing;
    for (int n : solved) {
        if (noted.find(n) == noted.end()) missing.push_back(n);
    }
    sort(missing.begin(), missing.end());

    cout << "Solved questions found: " << solved.size() << '\n';
    cout << "Notes found: " << noted.size() << '\n';
    cout << "Questions without notes: " << missing.size() << '\n';

    if (!missing.empty()) {
        cout << "\nList of missing notes (formatted as 4-digit numbers):\n";
        for (int n : missing) {
            cout << "LC " << format4(n) << '\n';
        }
    } else {
        cout << "\nAll solved questions have notes (according to scanned folders/files).\n";
    }

    return 0;
}
