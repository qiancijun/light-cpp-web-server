client:
	g++ src/util.cpp client.cpp -o client

server:
	g++ server.cpp src/Connection.cpp src/Acceptor.cpp src/util.cpp src/EventLoop.cpp src/Server.cpp src/Channel.cpp src/Epoll.cpp src/InetAddress.cpp src/Socket.cpp -o server

clean:
	rm server && rm client
