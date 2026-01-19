#include <iostream>
#include <unordered_set>
#include <array>
#include <vector>
#include <filesystem>
namespace fs = std::filesystem;

const std::string target = "../";
const std::string buildDir = "../build";

#include <array>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>

// Run a command and capture both output and exit code
struct CommandResult {
    std::string output;
    int exitCode;
};

CommandResult runCommandWithExit(const std::string& cmd) {
    std::array<char, 128> buffer{};
    std::string result;

    // Use popen to run command
    FILE* pipe = popen((cmd + " 2>&1").c_str(), "r");
    if (!pipe) throw std::runtime_error("popen() failed!");

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }

    int rc = pclose(pipe);
    int exitCode = WEXITSTATUS(rc);  // works on POSIX

    return {result, exitCode};
}


// Helper: draw a progress bar with absolute values
void showProgressBar(int current, int total) {
    const int barWidth = 40;
    float progress = static_cast<float>(current) / total;
    int pos = static_cast<int>(barWidth * progress);

    std::cout << "\rProgress [";
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }
    std::cout << "] " << int(progress * 100.0) << "% (" 
              << current << "/" << total << ")";
    std::cout.flush();
}

int totalFiles = 0;

int countFilesInFolder(fs::directory_entry folder) {
    int filesCount =0;
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.path().extension() != ".cpp") continue;
        filesCount++;
    }
    return filesCount;
}

std::vector<std::string> failedFiles;
std::vector<std::string> successFiles;
int processed = 0;

void checkFolder(fs::directory_entry folder) {
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.path().extension() != ".cpp") continue;

        std::string filename = entry.path().filename().string();
        std::string sourcePath = entry.path().string();
        std::string exePath = buildDir + "/" + entry.path().stem().string();

        // Compile
        auto compileResult = runCommandWithExit(
            "g++ -std=c++20 -I/home/sin/MEGA/Coding/LeetCode/include/ \"" +
            sourcePath + "\" -o \"" + exePath + "\""
        );

        if (compileResult.exitCode != 0) {
            failedFiles.push_back(filename + " (compile failed)\n" + compileResult.output);
        } else {
            // Run
            auto runResult = runCommandWithExit(exePath);
            if (runResult.exitCode == 0) {
                successFiles.push_back(filename);
            } else {
                failedFiles.push_back(filename + " (exit code " +
                                      std::to_string(runResult.exitCode) + ")\n" +
                                      runResult.output);
            }
        }

        ++processed;
        showProgressBar(processed, totalFiles);
    }
}


void printReport() {
    std::cout << "\n\n=== Summary Report ===\n";

    /*
    if (!successFiles.empty()) {
        std::cout << "Successful files:\n";
        for (const auto& f : successFiles) std::cout << " - " << f << "\n";
    }    
    */


    if (!failedFiles.empty()) {
        std::cout << "\nFiles with issues:\n";
        for (const auto& f : failedFiles) std::cout << " - " << f << "\n";
    } else {
        std::cout << "All files passed successfully! ✅\n";
    }

    if (successFiles.empty() && failedFiles.empty()) {
        std::cout << "No .cpp files found.\n";
    }
}

void checkAll() {
    if (!fs::exists(buildDir)) {
        fs::create_directory(buildDir);
    }

    std::unordered_set<std::string> exclude = {".vscode", "include", ".git", "build", "tools"};
    for (const auto& entry : fs::directory_iterator(target)) {
        std::string folderName = entry.path().filename().string();
        if (!fs::is_directory(entry.status())) continue;
        if (exclude.contains(folderName)) continue;
        totalFiles += countFilesInFolder(entry);
    }
    
    for (const auto& entry : fs::directory_iterator(target)) {
        std::string folderName = entry.path().filename().string();
        if (!fs::is_directory(entry.status())) continue;
        if (exclude.contains(folderName)) continue;
        checkFolder(entry);
    }

    printReport();
}

#include "bencher.hpp"

int main() {
    // use 2 mins
    BenchScope bench("Program test");
    checkAll();
}