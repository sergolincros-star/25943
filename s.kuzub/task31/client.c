#include "socket_io.h"

#include <signal.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc > 2) {
    fprintf(stderr, "Usage: %s [SOCKET_PATH]\n", argv[0]);
    return 1;
  }

  const char *path = argc == 2 ? argv[1] : DEFAULT_SOCKET_PATH;

  struct sockaddr_un addr;
  socklen_t len;
  int fd = open_socket(path, &addr, &len);
  if (fd == -1)
    return 1;

  if (connect(fd, (struct sockaddr *)&addr, len) == -1) {
    perror("connect");
    close(fd);
    return 1;
  }
  signal(SIGPIPE, SIG_IGN);

  char buf[BUFFER_SIZE];
  ssize_t n;
  while ((n = read_chunk(STDIN_FILENO, buf, sizeof(buf))) > 0) {
    if (write_all(fd, buf, (size_t)n) == -1) {
      perror("write socket");
      close(fd);
      return 1;
    }
  }
  if (n == -1)
    perror("read stdin");
  close(fd);
  return n == -1;
}
