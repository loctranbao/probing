#pragma once
#include <arpa/inet.h>
#include <fcntl.h>
#include <functional>
#include <netinet/in.h>
#include <print>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <memory>
#include <utility>

using std::function;
using std::println;
using std::string;
using std::shared_ptr;

using buffer = shared_ptr<char[]>;
using recv_complete_token = function<void(int, buffer)>;

int make_nonblocking(int fd) {
  int flags = fcntl(fd, F_GETFL, 0);
  if (flags == -1)
    return -1;
  return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

struct UDP_Server {
  UDP_Server(std::string address_, int port)
      : m_serverAddr(address_), m_serverPort(port) {
    m_serverFd = socket(AF_INET, SOCK_DGRAM, 0);
  }

  ~UDP_Server() {
    if(m_epollFd > 0) {
      close(m_epollFd);
    }
    
    if (m_serverFd > 0) {
      close(m_serverFd);
    }
  }

  void start() {
    if (m_serverFd < 0) {
      perror("Socket creation failed");
      exit(EXIT_FAILURE);
    }
    struct sockaddr_in address, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(m_serverPort);
    if (inet_pton(AF_INET, m_serverAddr.c_str(), &address.sin_addr) <= 0) {
      perror("Invalid address/ Address not supported");
      exit(EXIT_FAILURE);
    }
    if (bind(m_serverFd, (const struct sockaddr *)&address, sizeof(address)) <
        0) {
      perror("Bind failed");
      exit(EXIT_FAILURE);
    }
    println("UDP server is listening on port {}...\n", m_serverPort);
  }

  std::pair<int, buffer> do_recv() {
    buffer data = std::make_shared<char[]>(sizeof(int));
    auto n = recvfrom(m_serverFd, data.get(), sizeof(int), 0,
                              0, 0);
    return std::make_pair(0, data);

  }

  void run() {
    struct epoll_event events[64];
    struct sockaddr_in address, client_addr;
    socklen_t addr_len = sizeof(client_addr);  
    while (1) {

      int nfds = epoll_wait(m_epollFd, events, 64, -1);
      println("ndfs = {}", nfds);
      if (nfds < 0) {
        perror("epoll_wait");
        break;
      }

      for (int i = 0; i < nfds; ++i) {
        if (events[i].events & EPOLLIN) {
          // With EPOLLET, drain ALL queued datagrams until EAGAIN
          while (1) {
            int value{0};
            auto n = recvfrom(m_serverFd, &value, sizeof(int), 0,
                              (struct sockaddr *)&client_addr, &addr_len);
            if (n < 0) {
              if (errno == EWOULDBLOCK || errno == EAGAIN) {
                break; // No more packets right now
              }
              perror("recvfrom error");
              break;
            }
            println("received {} from client event : {}, server_fd {}", value,
                    (int)events[i].data.fd, m_serverFd);
            auto handler = (void*)events[i].data.ptr;
            buffer data = std::make_shared<char[]>(sizeof(int));
            recv_complete_token token = reinterpret_cast<void(*)(int, buffer)>(handler);
            token(0, data);
          }
        }
      }
    }
  }

  void setHandler(function<void(int)> handler) { m_handler = handler; }
  void addEpollRecvCallback(recv_complete_token token) {
    struct epoll_event ev;
    ev.events = EPOLLIN;     // Watch for incoming data (read-ready)
    auto ptr = reinterpret_cast<void*>(&token);
    ev.data.ptr = ptr;  // User data returned when the event triggers
    if (epoll_ctl(m_epollFd, EPOLL_CTL_ADD, m_serverFd, &ev) == -1) {
        perror("epoll_ctl: EPOLL_CTL_ADD");
    }    
  }

private:
  string m_serverAddr;
  int m_serverPort;
  int m_serverFd;
  int m_epollFd;
  function<void(int)> m_handler;
};