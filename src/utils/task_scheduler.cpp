#include "miraeboy/utils/task_scheduler.h"
#include "miraeboy/core/log.h"

namespace miraeboy {

TaskScheduler::TaskScheduler(uint32_t num_threads) : num_threads_(num_threads) {}

TaskScheduler::~TaskScheduler() {
    shutdown();
}

bool TaskScheduler::initialize() {
    scheduler_ = std::make_unique<enki::TaskScheduler>();

    enki::TaskSchedulerConfig config;
    if (num_threads_ > 0) {
        config.numTaskThreadsToCreate = num_threads_;
    }
    scheduler_->Initialize(config);

    MB_LOG_INFO("Task scheduler initialized with {} threads", scheduler_->GetNumTaskThreads());
    return true;
}

void TaskScheduler::shutdown() {
    if (scheduler_) {
        scheduler_->WaitforAllAndShutdown();
        scheduler_.reset();
    }
}

void TaskScheduler::run_parallel(uint32_t count, TaskFunc func) {
    struct ParallelTask : enki::ITaskSet {
        TaskFunc func;
        ParallelTask(uint32_t count, TaskFunc f)
            : enki::ITaskSet(count), func(std::move(f)) {}
        void ExecuteRange(enki::TaskSetPartition range, uint32_t /*threadnum*/) override {
            func(range.start, range.end);
        }
    };

    ParallelTask task(count, std::move(func));
    scheduler_->AddTaskSetToPipe(&task);
    scheduler_->WaitforTask(&task);
}

void TaskScheduler::run_async(std::function<void()> func) {
    struct AsyncTask : enki::ITaskSet {
        std::function<void()> func;
        explicit AsyncTask(std::function<void()> f)
            : enki::ITaskSet(1), func(std::move(f)) {}
        void ExecuteRange(enki::TaskSetPartition, uint32_t) override {
            func();
        }
    };

    // Note: caller must manage lifetime if needed
    auto* task = new AsyncTask(std::move(func));
    scheduler_->AddTaskSetToPipe(task);
}

void TaskScheduler::wait_all() {
    scheduler_->WaitforAll();
}

uint32_t TaskScheduler::thread_count() const {
    return scheduler_ ? scheduler_->GetNumTaskThreads() : 0;
}

} // namespace miraeboy
