#include "queue.hpp"
#include "udp_server.hpp"
#include <print>
#include <stdlib.h>
#include <thread>

#define PORT 8080
constexpr const char *SERVER_IP = "127.0.0.1";

using std::jthread;
using std::println;

struct Producer {
  Producer(Queue<int> &eq)
      : m_eq(eq), m_server(SERVER_IP, PORT),
        producer_thread(&Producer::start, this) {}
  void start() {
    m_server.setHandler([&](int value) { m_eq.enqueue(value); });
    m_server.start();
  }

private:
  Queue<int> &m_eq;
  UDP_Server m_server;
  jthread producer_thread;
};

struct EventLoop {

  EventLoop() : m_EventQueue{}, m_Producer(m_EventQueue) {}

  void run() {
    while (true) {
      println("waiting for data from data_generator source");
      auto task = m_EventQueue.dequeue();
      println("dispatch value {} from producer", task);
    }
  }

private:
  Queue<int> m_EventQueue;
  Producer m_Producer;
};

int main() {
  EventLoop eventloop;
  eventloop.run();
  return 0;
}