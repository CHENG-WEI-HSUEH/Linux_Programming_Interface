#include <iostream>
#include <thread>
#include <functional>
#include <chrono>
#include <vector>
#include "./ThreadQ/ThreadQ.hpp"

template <typename T>
void consumer (ThreadQ<T>& queue, int id) {
  while (true) {
    auto item = queue.pop();
    if (!item.has_value()) {
      std::cout << "Consumer " << id << " exiting." << std::endl;
      break;
    }
    std::cout << "Consumer " << id << " consumed: " << item.value() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}

template <typename T>
void producer (ThreadQ<T>& queue, int id, int count) {
  for (int i = 0; i < count; ++i) {
    int data = id * 100 + i;
    queue.push(static_cast<T>(data));
    std::cout << "Producer " << id << " produced: " << data << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(80));
  }
  std::cout << "Producer " << id << " finished producing." << std::endl;
}

int main(int argc, char* argv[]) {
  ThreadQ<int> queue(100);
  std::vector<std::thread> producers;
  std::vector<std::thread> consumers;

  // Start consumers
  for (int i = 0; i < 3; ++i) {
    consumers.emplace_back(consumer<int>, std::ref(queue), i);
  }

  // Start producers
  for (int i = 0; i < 2; ++i) {
    producers.emplace_back(producer<int>, std::ref(queue), i, 10);
  }

  // Wait for producers to finish
  for (auto& p: producers) {
    p.join();
  }

  // Shutdown the queue to signal consumers to exit
  queue.shutdown();

  // Wait for consumers to finish
  for (auto& c: consumers) {
    c.join();
  }

  std::cout << "All producers and consumers have finished." << std::endl;
  return 0;
} 
