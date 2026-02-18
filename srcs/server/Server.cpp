/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 15:36:29 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 23:54:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Server::Server(Config &config) : config_(config.getServerConfig()), portIsConfig_(), socketIsPort_(), pollFds_(), clients_() {
	
	// Fills portIsConfig map
	for (size_t i = 0; i < this->config_.size(); ++i) {
		
		std::vector<int>	listenedPorts = this->config_[i].getListen();
		for (std::vector<int>::iterator it = listenedPorts.begin(); it != listenedPorts.end(); ++it) {
			
			int	port = *it;
			this->portIsConfig_[port].push_back(&this->config_[i]);
		}
	}

	// Creates sockets
	for (std::map<int, std::vector<ServerConfig *> >::iterator it = portIsConfig_.begin(); it != portIsConfig_.end(); ++it) {

		int	status;
		int	port = it->first;

		// Prepare data for socket
		sockaddr_in	socketData;
		memset(&socketData, 0, sizeof(socketData));
		socketData.sin_family = AF_INET; // address type=IPv4
		socketData.sin_port = htons(port); // port
		socketData.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // localhost
		
		// Create socket
		int	socketFd = socket(AF_INET, SOCK_STREAM, 0);
		if (socketFd == -1)
			throw SocketCreateFailure();
		std::cout << "Created socket fd : " << socketFd << std::endl;
		
		// Make socket non blocking
		status = fcntl(socketFd, F_SETFL, O_NONBLOCK);
		if (status == -1)
			throw FcntlFailure();

		// Make socket instantly reusable
		int	optValue = 1;
		status = setsockopt(socketFd, SOL_SOCKET, SO_REUSEADDR, &optValue, sizeof(optValue));
		if (status == -1)
			throw SetSockOptFailure();

		// Bind socket to port
		status = bind(socketFd, (struct sockaddr *)&socketData, sizeof(socketData));
		if (status == -1)
			throw SocketBindFailure();
		std::cout << "Socket fd : " << socketFd << " is bound to port : " << port << std::endl;

		// Make socket listen its port
		status = listen(socketFd, MAX_CONNECTIONS);
		if (status == -1)
			throw SocketListenFailure();
		std::cout << "Socket fd : " << socketFd << " is listening on port : " << port << std::endl;

		// Filling socketIsPort map
		this->socketIsPort_[socketFd] = port;
	}

	// Prepare data for poll
	for (std::map<int, int>::iterator it = socketIsPort_.begin(); it != socketIsPort_.end(); ++it) {
		// pollfd	pollFd;
	
		// pollFd.fd = it->first;
		// pollFd.events = POLLIN;
		// pollFd.revents = 0;
		// this->pollFds_.push_back(pollFd);
		addFdPoll(it->first);
		std::cout << "Added fd : " << it->first << " to poll" << std::endl;
	}
}

Server::~Server() {
	
	for (std::map<int, int>::iterator it = this->socketIsPort_.begin(); it != this->socketIsPort_.end(); ++it) {
		int status;
		int	socketFd = it->first;
		status = close(socketFd);
		if (status == -1)
			std::cout << "Error: Failed to close fd" << std::endl;
		std::cout << "Closed socket fd : " << socketFd << std::endl;
	}
}

// Add fd in poll
void	Server::addFdPoll(int const &fd) {

	pollfd	pollFd;

	pollFd.fd = fd;
	pollFd.events = POLLIN;
	pollFd.revents = 0;
	this->pollFds_.push_back(pollFd);
}

int		Server::acceptClient(int const &fd) {

	sockaddr_storage	clientAddress;
	socklen_t			clientAddressLen = sizeof(clientAddress);

	int clientFd = accept(fd, (struct sockaddr *)&clientAddress, &clientAddressLen);
	if (clientFd == -1) {
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return (clientFd);
		throw AcceptFailure();
	}
	return (clientFd);
}

void	Server::closeClient(int const &clientFd) {
	
	int status = close(clientFd);
	if (status == -1)
		throw CloseFailure();
	std::cout << "Closed socket fd : " << clientFd << std::endl;
}

void	Server::run() {
	
	// Request loop
	while (true) {

		// Poll
		int status = poll(pollFds_.data(), pollFds_.size(), -1);
		if (status == -1)
			throw PollFailure();
		
		for (size_t i = 0; i < pollFds_.size(); ++i) {
			
			// Skip fds without event
			if (!(pollFds_[i].revents))
				continue;
			
			// Fd where an event occured
			int	listeningFd = pollFds_[i].fd;
			
			// Client closes connection from server
			if (pollFds_[i].revents & (POLLHUP | POLLERR | POLLNVAL)) {
				closeClient(listeningFd);
				continue;
			}
			
			// Check if listeningFd is a server socket
			if (socketIsPort_.count(listeningFd)) {
				
				// Accept client connection, leading to creating a socket for client
				int	clientFd = acceptClient(listeningFd);
				int	port = this->socketIsPort_[listeningFd];
				std::cout << "New connection in port : " << port << std::endl;
				std::cout << "Created client fd : " << clientFd << " connected on port : " << port << std::endl;

				// Make client socket non blocking
				status = fcntl(clientFd, F_SETFL, O_NONBLOCK);
				if (status == -1)
					throw FcntlFailure();

				// Add client fd to poll
				addFdPoll(clientFd);
				std::cout << "Added fd : " << clientFd << " to poll" << std::endl;
			}
			// listeningFd is a client socket
			else {
				// handleRequest(listeningFd);
			}
		}
	}
}
