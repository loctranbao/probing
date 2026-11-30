#include <arpa/inet.h>
#include <iostream>
#include <random>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int rand_in_range(int min, int max) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> distrib(min, max);
  int random_num = distrib(gen);
  return random_num;
}

constexpr int PORT = 8080;
constexpr const char *SERVER_IP = "127.0.0.1";

int main() {
  // 1. Create UDP socket (SOCK_DGRAM specifies UDP)
  int sock = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock < 0) {
    std::perror("Socket creation failed");
    return 1;
  }

  // 2. Configure the server address structure
  sockaddr_in server_addr{};
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);

  // Convert IPv4 address from text to binary form
  if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
    std::cerr << "Invalid address / Address not supported\n";
    close(sock);
    return 1;
  }

  for (int i = 0; i < 100; ++i) {
    // 3. Send a message to the server
    usleep(1000 * 100 * rand_in_range(5, 10));
    ssize_t sent_bytes = sendto(
        sock, &i, sizeof(int), 0,
        reinterpret_cast<struct sockaddr *>(&server_addr), sizeof(server_addr));
    if (sent_bytes < 0) {
      std::perror("Send failed");
      close(sock);
      return 1;
    }
    printf("send %d to server\n", i);
  }

  // 5. Close the socket
  close(sock);
  return 0;
}
