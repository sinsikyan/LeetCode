#pragma once

#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>

class TaskPool {
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex mtx;
    std::condition_variable cv;
    bool stop;

    void worker() {
        while (true) {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [this] { return stop || !tasks.empty(); });
                if (stop && tasks.empty()) return;
                task = std::move(tasks.front());
                tasks.pop();
            }
            task();
        }
    }

public:
    TaskPool(size_t numThreads = std::thread::hardware_concurrency()) : stop(false) {
        if (numThreads == 0) numThreads = 2;
        // fallback if hardware_concurrency() fails
        for (size_t i = 0; i < numThreads; ++i) {
            workers.emplace_back([this] { worker(); });
        }
    }

    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) {
        using return_type = std::invoke_result_t<F, Args...>;
        auto packaged = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );
        std::future<return_type> res = packaged->get_future();
        {
            std::unique_lock<std::mutex> lock(mtx);
            if (stop) throw std::runtime_error("enqueue on stopped TaskPool");
            tasks.emplace([packaged] { (*packaged)(); });
        }
        cv.notify_one();
        return res;
    }

    ~TaskPool() {
        {
            std::unique_lock<std::mutex> lock(mtx);
            stop = true;
        }
        cv.notify_all();
        for (auto& worker : workers) worker.join();
    }

    // New function to get number of pending tasks
    size_t pendingTasks() {
        std::unique_lock<std::mutex> lock(mtx);
        return tasks.size();
    }

    // Continuously print pending tasks until queue is empty
    void printPendingTasksLoop(int intervalMs = 500) {
        while (true) {
            size_t count = pendingTasks();
            std::cout << "\rPending tasks: " << count << " " << std::flush;
            if (count == 0) break;  // stop when no tasks remain
            std::this_thread::sleep_for(std::chrono::milliseconds(intervalMs));
        }
        std::cout << std::endl; // final newline after finishing
    }

};