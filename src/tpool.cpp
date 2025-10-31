#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

std::queue<std::function<void()>> tasks;
std::mutex mtx;
std::condition_variable cv;
bool stop = false;

void worker(int id) {//worker 0 for example, 
    while (true) {
        std::function<void()> job;
        {
            std::unique_lock<std::mutex> lock(mtx);//lock the shared task queue (mutex) 
                                                   //only one thread can hold the lock at a time.
            cv.wait(lock, [] { return !tasks.empty() || stop; });// wait here untill task available or stop (busy wait)
            if (stop && tasks.empty()) return;//if it happen return, or if not go grab a task
            job = std::move(tasks.front());//grab a task
            tasks.pop();// remove grabbed task
            std::cout << "Worker " << id << " got a job\n";
        }
        job(); // run the task
    }
}

int main() {
    std::vector<std::thread> workers;
    for (int i = 0; i < 3; ++i)
        workers.emplace_back(worker, i);

    // Add 5 tasks
    for (int i = 0; i < 5; ++i) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            tasks.push([i] {
                std::cout << "  Task " << i << " running...\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                std::cout << "  Task " << i << " done!\n";
            });
        }
        cv.notify_one(); // wake a worker
    }

    // wait a bit then stop
    std::this_thread::sleep_for(std::chrono::seconds(3));
    {
        std::lock_guard<std::mutex> lock(mtx);
        stop = true;
    }
    cv.notify_all();

    for (auto &w : workers) w.join();
    std::cout << "All tasks finished!\n";
}
