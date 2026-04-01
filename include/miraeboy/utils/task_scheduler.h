#pragma once

#include <enkiTS/TaskScheduler.h>
#include <functional>
#include <memory>

namespace miraeboy {

class TaskScheduler {
public:
    explicit TaskScheduler(uint32_t num_threads = 0);
    ~TaskScheduler();

    TaskScheduler(const TaskScheduler&) = delete;
    TaskScheduler& operator=(const TaskScheduler&) = delete;

    bool initialize();
    void shutdown();

    using TaskFunc = std::function<void(uint32_t start, uint32_t end)>;

    void run_parallel(uint32_t count, TaskFunc func);
    void run_async(std::function<void()> func);
    void wait_all();

    uint32_t thread_count() const;

    enki::TaskScheduler& native() { return *scheduler_; }

private:
    uint32_t num_threads_;
    std::unique_ptr<enki::TaskScheduler> scheduler_;
};

} // namespace miraeboy
