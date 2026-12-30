#ifndef _THREADQ_HPP_
#define _THREADQ_HPP_

#include <condition_variable>
#include <queue>
#include <optional>
#include <utility>
#include <mutex>

template <typename T>
class ThreadQ {
  public:
    ThreadQ(int max_size) : max_size_(max_size) {}
    ~ThreadQ() = default;

    ThreadQ(const ThreadQ&) = delete;
    ThreadQ& operator=(const ThreadQ&) = delete;

    // Retrieves an item from the queue. If the queue is empty, it will block until an item is available or the queue is closed.
    bool push(T&& item) {
      {
        std::lock_guard<std::mutex> lock(mutex_);
        if (is_closed_) {
          return false;
        }

        // Circular buffer behavior: if the queue is full, remove the oldest item before adding the new one
        if (queue_.size() >= max_size_) {
          queue_.pop(); // Remove the oldest item to make space for the new item
          std::cout << "Queue is full. Oldest item removed to make space for new item." << std::endl;
        }

        queue_.push(std::move(item));
      }
      cv_.notify_one();
      return true;
    }


    std::optional<T> pop() {
      
      std::unique_lock<std::mutex> lock(mutex_);

      cv_.wait(lock, [this]() {
        return !queue_.empty() || is_closed_;
      });

      if (queue_.empty() && is_closed_) {
        return std::nullopt;
      }

      T item = std::move(queue_.front());
      queue_.pop();
      return item;
    }


    void shutdown() {
      {
        std::lock_guard<std::mutex> lock(mutex_);
        while (!queue_.empty()) {
          queue_.pop();
        }
        is_closed_ = true;
      }
      cv_.notify_all();
    }
    
    bool open() {
      std::lock_guard<std::mutex> lock(mutex_);
      is_closed_ = false;
      return true;
    }
    
  private:
    std::queue<T> queue_;
    std::mutex mutex_;
    bool is_closed_ = false;
    bool is_full_ = false;
    int max_size_ = 100;
    std::condition_variable cv_;
};
#endif 