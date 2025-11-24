// TaskScheduler.h (Создайте этот файл)
#pragma once

#include <queue>
#include <mutex>
#include <functional>
#include <Ultralight/platform/Platform.h>

namespace API {

    class TaskScheduler {
    public:
        using Task = std::function<void()>;

        static TaskScheduler& GetInstance() {
            static TaskScheduler instance;
            return instance;
        }

        // Используется в фоновом потоке для постановки задачи
        void PostTask(Task task) {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                task_queue_.push(std::move(task));
            }
            // Вызываем Wakeup, чтобы уведомить главный поток (Renderer/App) о новой задаче.
            // ultralight::Platform::instance().
        }

        // Используется ИСКЛЮЧИТЕЛЬНО в ГЛАВНОМ ПОТОКЕ (UI) для выполнения задач
        void RunTasks() {
            std::queue<Task> tasks_to_run;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                tasks_to_run.swap(task_queue_);
            }

            while (!tasks_to_run.empty()) {
                tasks_to_run.front()(); // Выполнение JS API в главном потоке
                tasks_to_run.pop();
            }
        }

    private:
        std::queue<Task> task_queue_;
        std::mutex mutex_;
        TaskScheduler() = default;
        ~TaskScheduler() = default;
        // Запрет копирования
        TaskScheduler(const TaskScheduler&) = delete;
        TaskScheduler& operator=(const TaskScheduler&) = delete;
    };

} // namespace API