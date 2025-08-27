#pragma once
#include <functional>

class EventLoop;
class Socket;
class Channel;
class Acceptor {
 private:
  EventLoop* loop;
  Socket* sock;
  Channel* acceptChannel;

 public:
  Acceptor(EventLoop* _loop);
  ~Acceptor();
  void acceptConnection();
  std::function<void(Socket*)> newConnectionCallback;
  void setNewConnectionCallback(std::function<void(Socket*)>);
};
