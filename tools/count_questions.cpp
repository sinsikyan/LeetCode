#include <filesystem>
namespace fs = std::filesystem;

#include <unordered_set>
#include <iostream>
using namespace std;

const string target = "../";

int main() {
    unordered_set<string> exclude = {".vscode", "include", ".git", "build", "tools"};
    unordered_set<string> questions;

    for (const auto& folder : fs::directory_iterator(target)) {
        string folderName = folder.path().filename().string();
        if (!fs::is_directory(folder.status())) continue;
        if (exclude.contains(folderName)) continue;

        for (const auto& file : fs::directory_iterator(folder)) {
            string fileName = file.path().filename().string();
            string question = fileName.substr(0, 4);
            questions.insert(question);
        }
    }

    cout << "You have completed " << questions.size() << " questions" << endl;
}