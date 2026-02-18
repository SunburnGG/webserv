/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 15:36:29 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 15:15:53 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Server::Server(Config &config) : config_(config.getServerConfig()), portIsConfig_(), socketIsPort_(), clients_() {
	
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

void	Server::run() {

	std::cout << "Number of opened fds : " << this->portIsConfig_.size() << std::endl;

	// Setup pollFds for poll
	size_t	numberFds = this->socketIsPort_.size();
	pollfd	pollFds[numberFds];
	for (struct { std::map<int, int>::iterator	it; size_t i; } iter = { socketIsPort_.begin(), 0 }; iter.it != socketIsPort_.end() && iter.i < numberFds; ++iter.it, ++iter.i ) {
		pollFds[iter.i].fd = iter.it->first; // socketFd
		pollFds[iter.i].events = POLLIN; // has something to read in fd
	}
	
	// Request loop
	while (true) {

		// Poll
		int status;
		status = poll(pollFds, numberFds, 0);
		if (status == -1)
			throw PollFailure();
		
		for (size_t j = 0; j < numberFds; ++j) {
			if (pollFds[j].revents & POLLIN) {
				// Set up data for client
				int	listeningFd = pollFds[j].fd;
				sockaddr_storage	clientAddress;
				socklen_t			clientAddressLen = sizeof(clientAddress);
				
				// Accept client connection, leading to creating a socket for client
				int	clientFd = accept(listeningFd, (struct sockaddr *)&clientAddress, &clientAddressLen);
				if (clientFd == -1)
					throw AcceptFailure();
				
				// Make client socket non blocking
				status = fcntl(clientFd, F_SETFL, O_NONBLOCK);
				if (status == -1)
					throw FcntlFailure();

				std::cout << "New connection in port : " << pollFds[j].fd << std::endl;
			}
		}
	}
}
