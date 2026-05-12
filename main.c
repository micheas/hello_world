#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
  const int port_number = 8080;
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(port_number);
  server.sin_addr.s_addr = htonl(INADDR_ANY);
  bind(server_socket, (struct sockaddr*) &server, sizeof(server));
  listen(server_socket, 128);
  for (;;) {
    int client_socket = accept(server_socket, NULL, NULL);
    char response[] = "HTTP/1.0 200 OK\r\nContent-Length: 13\r\nConnection: close\r\n\r\nHello, world!";
    for (int sent = 0; sent < sizeof(response); sent += send(client_socket, response+sent, sizeof(response)-sent, 0));
    close(client_socket);
  }
  return 0;
}
