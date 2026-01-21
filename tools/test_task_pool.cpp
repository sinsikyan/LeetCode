#include "task_pool.hpp"
#include <cassert>
#include <chrono>
#include <iostream>
#include <atomic>

// Test 1: Basic task execution
void test_basic_execution() {
    std::cout << "\n=== Test 1: Basic Task Execution ===" << std::endl;
    TaskPool pool(2);
    
    int result = 0;
    auto future = pool.enqueue([&result]() {
        result = 42;
    });
    
    future.get();
    assert(result == 42);
    std::cout << "✓ Task executed successfully, result = " << result << std::endl;
}

// Test 2: Multiple tasks
void test_multiple_tasks() {
    std::cout << "\n=== Test 2: Multiple Tasks ===" << std::endl;
    TaskPool pool(2);
    
    std::vector<std::future<int>> futures;
    for (int i = 0; i < 10; ++i) {
        futures.push_back(pool.enqueue([i]() { return i * 2; }));
    }
    
    for (int i = 0; i < 10; ++i) {
        int result = futures[i].get();
        assert(result == i * 2);
    }
    std::cout << "✓ All 10 tasks executed successfully" << std::endl;
}

// Test 3: Task with return value
void test_return_value() {
    std::cout << "\n=== Test 3: Task with Return Value ===" << std::endl;
    TaskPool pool(1);
    
    auto future = pool.enqueue([](int a, int b) { return a + b; }, 5, 3);
    int result = future.get();
    assert(result == 8);
    std::cout << "✓ Task returned correct value: " << result << std::endl;
}

// Test 4: Void task
void test_void_task() {
    std::cout << "\n=== Test 4: Void Task ===" << std::endl;
    TaskPool pool(1);
    
    std::atomic<bool> executed(false);
    auto future = pool.enqueue([&executed]() {
        executed = true;
    });
    
    future.get();
    assert(executed);
    std::cout << "✓ Void task executed successfully" << std::endl;
}

// Test 5: Task with multiple arguments
void test_multiple_arguments() {
    std::cout << "\n=== Test 5: Task with Multiple Arguments ===" << std::endl;
    TaskPool pool(1);
    
    auto future = pool.enqueue(
        [](int a, int b, int c) { return a + b * c; },
        10, 5, 3
    );
    
    int result = future.get();
    assert(result == 25);  // 10 + 5*3 = 25
    std::cout << "✓ Task with 3 arguments executed, result = " << result << std::endl;
}

// Test 6: Concurrent task execution
void test_concurrent_execution() {
    std::cout << "\n=== Test 6: Concurrent Task Execution ===" << std::endl;
    TaskPool pool(4);
    
    std::atomic<int> counter(0);
    std::vector<std::future<void>> futures;
    
    for (int i = 0; i < 20; ++i) {
        futures.push_back(pool.enqueue([&counter]() {
            counter++;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }));
    }
    
    for (auto& f : futures) {
        f.get();
    }
    
    assert(counter == 20);
    std::cout << "✓ All 20 concurrent tasks executed, counter = " << counter << std::endl;
}

// Test 7: Pending tasks count
void test_pending_tasks() {
    std::cout << "\n=== Test 7: Pending Tasks Count ===" << std::endl;
    TaskPool pool(1);  // Single thread to allow tasks to queue
    
    std::vector<std::future<void>> futures;
    for (int i = 0; i < 5; ++i) {
        futures.push_back(pool.enqueue([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }));
    }
    
    size_t pending = pool.pendingTasks();
    std::cout << "Pending tasks: " << pending << std::endl;
    assert(pending >= 0 && pending <= 5);
    
    for (auto& f : futures) {
        f.get();
    }
    
    pending = pool.pendingTasks();
    assert(pending == 0);
    std::cout << "✓ Pending tasks correctly reported as: " << pending << std::endl;
}

// Test 8: Task exception handling
void test_exception_handling() {
    std::cout << "\n=== Test 8: Exception Handling ===" << std::endl;
    TaskPool pool(1);
    
    auto future = pool.enqueue([]() {
        throw std::runtime_error("Test exception");
    });
    
    try {
        future.get();
        assert(false);  // Should not reach here
    } catch (const std::runtime_error& e) {
        std::cout << "✓ Exception caught correctly: " << e.what() << std::endl;
    }
}

// Test 9: Custom function object
void test_custom_function_object() {
    std::cout << "\n=== Test 9: Custom Function Object ===" << std::endl;
    TaskPool pool(1);
    
    struct Multiplier {
        int factor;
        Multiplier(int f) : factor(f) {}
        int operator()(int x) const { return x * factor; }
    };
    
    Multiplier mul(7);
    auto future = pool.enqueue(mul, 6);
    int result = future.get();
    assert(result == 42);
    std::cout << "✓ Custom function object executed, result = " << result << std::endl;
}

// Test 10: Default thread count
void test_default_thread_count() {
    std::cout << "\n=== Test 10: Default Thread Count ===" << std::endl;
    TaskPool pool;  // Default constructor
    
    auto future = pool.enqueue([]() { return 100; });
    int result = future.get();
    assert(result == 100);
    std::cout << "✓ Pool with default thread count works correctly" << std::endl;
}

// Test 11: Single thread pool
void test_single_thread_pool() {
    std::cout << "\n=== Test 11: Single Thread Pool ===" << std::endl;
    TaskPool pool(1);
    
    std::vector<std::future<int>> futures;
    for (int i = 0; i < 5; ++i) {
        futures.push_back(pool.enqueue([i]() { return i; }));
    }
    
    for (int i = 0; i < 5; ++i) {
        assert(futures[i].get() == i);
    }
    std::cout << "✓ Single thread pool executed 5 tasks sequentially" << std::endl;
}

// Test 12: Lambda with captures
void test_lambda_with_captures() {
    std::cout << "\n=== Test 12: Lambda with Captures ===" << std::endl;
    TaskPool pool(2);
    
    int x = 10;
    int y = 20;
    auto future = pool.enqueue([x, y]() { return x + y; });
    
    int result = future.get();
    assert(result == 30);
    std::cout << "✓ Lambda with captures executed, result = " << result << std::endl;
}

// Test 13: Enqueue after destruction should fail
void test_enqueue_after_destruction() {
    std::cout << "\n=== Test 13: Enqueue After Destruction ===" << std::endl;
    
    TaskPool* pool = new TaskPool(1);
    delete pool;
    
    // Note: We can't actually test enqueuing after deletion as it would be UB
    // This test documents that the pool properly cleans up
    std::cout << "✓ Pool destructor executed successfully" << std::endl;
}

// Test 14: Large number of tasks
void test_large_number_of_tasks() {
    std::cout << "\n=== Test 14: Large Number of Tasks ===" << std::endl;
    TaskPool pool(4);
    
    const int NUM_TASKS = 100;
    std::vector<std::future<int>> futures;
    
    for (int i = 0; i < NUM_TASKS; ++i) {
        futures.push_back(pool.enqueue([i]() { return i; }));
    }
    
    int sum = 0;
    for (int i = 0; i < NUM_TASKS; ++i) {
        sum += futures[i].get();
    }
    
    int expected = (NUM_TASKS - 1) * NUM_TASKS / 2;  // Sum of 0 to 99
    assert(sum == expected);
    std::cout << "✓ Executed " << NUM_TASKS << " tasks, sum = " << sum << std::endl;
}

// Test 15: Mixed return types
void test_mixed_operations() {
    std::cout << "\n=== Test 15: Mixed Return Types ===" << std::endl;
    TaskPool pool(2);
    
    // Task returning int
    auto f1 = pool.enqueue([]() { return 42; });
    
    // Task returning void
    std::atomic<bool> flag(false);
    auto f2 = pool.enqueue([&flag]() { flag = true; });
    
    // Task returning double
    auto f3 = pool.enqueue([]() { return 3.14; });
    
    assert(f1.get() == 42);
    f2.get();
    assert(flag);
    assert(f3.get() > 3.0);
    
    std::cout << "✓ Mixed return types executed correctly" << std::endl;
}

int main() {
    std::cout << "====== TaskPool Test Suite ======" << std::endl;
    
    try {
        test_basic_execution();
        test_multiple_tasks();
        test_return_value();
        test_void_task();
        test_multiple_arguments();
        test_concurrent_execution();
        test_pending_tasks();
        test_exception_handling();
        test_custom_function_object();
        test_default_thread_count();
        test_single_thread_pool();
        test_lambda_with_captures();
        test_enqueue_after_destruction();
        test_large_number_of_tasks();
        test_mixed_operations();
        
        std::cout << "\n====== All Tests Passed! ======\n" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n✗ Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
