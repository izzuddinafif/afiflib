#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int main() {
  int client_fd;
  client_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (client_fd == -1) {
    printf("failed to create socket: %s\n", strerror(errno));
    return 1;
  }

  struct sockaddr_in serv_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(6379),
      .sin_addr = {.s_addr = htonl(INADDR_LOOPBACK)}};

  socklen_t serv_addr_len = sizeof serv_addr;
  int success =
      connect(client_fd, (struct sockaddr *)&serv_addr, serv_addr_len);
  if (success != 0) {
    printf("failed to connect to server: %s\n", strerror(errno));
  }
  char buffer[1024];
  ssize_t bytes_read = recv(client_fd, buffer, sizeof buffer, 0);
  if (bytes_read == -1) {
    printf("failed to read from socket: %s\n", strerror(errno));
  } else {
    printf("received %zd bytes: %.*s\n", bytes_read, (int)bytes_read, buffer);
  }
}
