#pragma once

#include <condition_variable>
#include <list>
#include <mutex>

template <typename T> struct Queue {
  void enqueue(T);
  T dequeue();

private:
  std::condition_variable m_cv;
  std::list<T> m_queue;
  std::mutex m_mutex;
};

template <typename T> void Queue<T>::enqueue(T task) {
  // add task to queue
  {
    std::lock_guard lock(m_mutex);
    m_queue.push_front(std::forward<T>(task));
  }
  // notify task available
  m_cv.notify_one();
}

template <typename T> T Queue<T>::dequeue() {
  // block if queue is empty
  std::unique_lock lk(m_mutex);
  m_cv.wait(lk, [this] { return !(this->m_queue.empty()); });
  // remove front task from queue
  auto task = m_queue.back();
  m_queue.pop_back();
  // return that task
  return task;
}