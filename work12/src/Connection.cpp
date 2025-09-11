
#include "Connection.h"

#include <errno.h>
#include <stdio.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>

#include "Buffer.h"
#include "Channel.h"
#include "Socket.h"
#include "util.h"
#define READ_BUFFER 1024

Connection::Connection(EventLoop* _loop, Socket* _sock)
    : loop(_loop), sock(_sock), channel(nullptr) {
  channel = new Channel(loop, sock->getFd());
  std::function<void()> cb = std::bind(&Connection::echo, this, sock->getFd());
  channel->setReadCallback(cb);
  channel->enableReading();
  readBuffer = new Buffer();
}

Connection::~Connection() {
  delete channel;
  delete sock;
}

void Connection::echo(int sockfd) {
  char buf[READ_BUFFER];  // 这个大小不影响
  while (true) {
    bzero(&buf, sizeof buf);
    ssize_t bytes_read = read(sockfd, buf, sizeof buf);
    if (bytes_read > 0) {
      // printf("message from client fd %d: %s\n", sockfd, buf);
      readBuffer->append(buf, bytes_read);
      continue;
    } else if (bytes_read == -1 &&
               ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
      printf("finish reading once, errno: %d\n", errno);
      printf("message from client fd %d: %s\n", sockfd, readBuffer->c_str());
      errif(write(sockfd, readBuffer->c_str(), readBuffer->size()) == -1,
            "socket write error");
      readBuffer->clear();
      break;
    } else if (bytes_read == 0) {
      // EOF
      printf("EOF, client fd %d disconnected\n", sockfd);
      deleteConnectionCallback(sockfd);
      break;
    }
  }
}

void Connection::send(int sockfd) {
  char buf[readBuffer->size()];
  strcpy(buf, readBuffer->c_str());
  int data_size = readBuffer->size();
  int data_left = data_size;
  while (data_left > 0) {
    ssize_t bytes_write = write(sockfd, buf + data_size - data_left, data_left);
    if (bytes_write == -1 && errno == EAGAIN) {
      break;
    }
    data_left -= bytes_write;
  }
}

void Connection::setDeleteConnectionCallback(std::function<void(int)> _cb) {
  deleteConnectionCallback = _cb;
}
