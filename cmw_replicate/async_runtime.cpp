#include "queue.hpp"
#include "udp_server.hpp"
#include <functional>
#include <memory>
#include <thread>
#include <tuple>
#include <utility>

using std::function;
using std::jthread;
using std::make_tuple;
using std::shared_ptr;
using std::tuple;
using buffer = shared_ptr<char[]>;
using complete_token = function<void(int, buffer)>;
// come back later to reduce complete_token copy cost
using work_token = function<tuple<int, buffer, complete_token>(void)>;
using dispatch_token = function<void(void)>;

struct dispatcher {
  void run() {
    auto do_dispatch = [&]() {
      while (true) {
        auto dispatched = m_queue.dequeue();
        dispatched();
      }
    };
    m_dispatch_thread = jthread(do_dispatch);
  }
  void post(dispatch_token token) { m_queue.enqueue(token); }

private:
  Queue<dispatch_token> m_queue;
  jthread m_dispatch_thread;
};

struct worker {
  void run(UDP_Server &server, dispatcher &completion_dispatcher) {
    auto do_work = [&]() {
      while (true) {
        auto task = m_queue.dequeue();
        auto [ec, data, token] = task();
        completion_dispatcher.post([ec, data, token]() { token(ec, data); });
      }
    };
    // m_worker_thread = jthread(do_work);
    do_work();
  }
  void post(work_token work) { m_queue.enqueue(work); }

private:
  Queue<work_token> m_queue;
  // jthread m_worker_thread;
};

struct server {
  server(const char *addr, int port) : m_server(addr, port) {}

  void run() {
    m_completion_dispatcher.run();
    m_server.start();
    m_worker.run(m_server, m_completion_dispatcher);
  }
  void async_recvfrom(complete_token on_complete) {
    m_worker.post([this, on_complete]() {
      auto [ec, data] = this->m_server.do_recv();
      return make_tuple(ec, data, on_complete);
    });
  }
  void on_recvfrom_complete(int ec, buffer data) {
    async_recvfrom([this](int ec_, buffer data_) {
      this->on_recvfrom_complete(ec_, data_);
    });
  }

private:
  UDP_Server m_server;
  dispatcher m_completion_dispatcher;
  worker m_worker;
};

int main() {

  // event_loop dispatcher;
  server server_("127.0.0.1", 8080);
  server_.async_recvfrom([&server_](int ec, buffer data) {
    server_.on_recvfrom_complete(ec, data);
  });
  server_.run();

  return 0;
}