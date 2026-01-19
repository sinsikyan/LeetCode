#include "task_pool.hpp"
#include <filesystem>
#include <unordered_set>
#include <iostream>
namespace fs = std::filesystem;

const std::string target = "../";
const std::string buildDir = "../build";

// Helper: run a command and capture its output
std::string runCommand(const std::string& cmd) {
    struct PcloseDeleter {
        void operator()(FILE* f) const {
            if (f) pclose(f);
        }
    };

    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, PcloseDeleter> pipe(popen(cmd.c_str(), "r"), PcloseDeleter());
    if (!pipe) throw std::runtime_error("popen() failed!");
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

struct CheckResult {
    bool success;
    std::string msg;
};

CheckResult checkFile(fs::directory_entry entry) {
    std::string filename = entry.path().filename().string();

    std::string sourcePath = entry.path().string();
    std::string exePath = buildDir + "/" + entry.path().stem().string();

    // Compile with full path
    std::string compileCmd = "g++ -std=c++20 -I/home/sin/MEGA/Coding/LeetCode/include/ \"" + sourcePath + "\" -o \"" + exePath + "\" 2>&1";
    std::string compileOutput = runCommand(compileCmd);

    if (!compileOutput.empty()) {
        return CheckResult{false, filename + " (compile failed)\n" + compileOutput};
    }
    // Run
    std::string runOutput = runCommand(exePath);
    if (runOutput.find("✅") != std::string::npos) {
        return CheckResult{true, filename};
    } else {
        return CheckResult{false, filename + " (no ✅ in output)\n" + runOutput};
    }
}

void checkAll() {
    if (!fs::exists(buildDir)) {
        fs::create_directory(buildDir);
    }

    std::unordered_set<std::string> exclude = {".vscode", "include", ".git", "build", "tools"};
    std::vector<std::future<CheckResult>> results;
    TaskPool pool;

    for (const auto& folder : fs::directory_iterator(target)) {
        std::string folderName = folder.path().filename().string();
        if (!fs::is_directory(folder.status())) continue;
        if (exclude.contains(folderName)) continue;
        for (const auto& file : fs::directory_iterator(folder)) {
            if (file.path().extension() != ".cpp") continue;
            results.push_back(pool.enqueue([file]() {
                return checkFile(file);
            }));
        }
    }

    pool.printPendingTasksLoop();

    std::cout << "\n=== Summary Report ===\n";
    if (results.size() == 0) {
        std::cout << "No .cpp files found.\n";
        return;
    }
    bool allPassed = true;
    for (int i=0; i<results.size(); i++) {
        CheckResult result = results[i].get();
        if (result.success == false) {
            std::cout<<result.msg;
            allPassed = false;
        }
    }
    if (allPassed) {
        std::cout << "All files passed successfully! ✅\n";
    }
}

#include "bencher.hpp"

int main() {
    // used 1 min
    BenchScope bench("multi-thread implementation");
    checkAll();
}