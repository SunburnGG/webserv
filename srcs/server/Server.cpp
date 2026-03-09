/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 15:36:29 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/09 02:52:03 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Server::Server(ConfigParser const &config) : config_(config), portIsConfig_(), socketIsPort_(), pollFds_(), clients_() {
	
	std::cout << GREEN << "Webserv: Initialization..." << std::endl;
	// Fills portIsConfig map
	const std::vector<ServerConfig> &serverBlocks = config.getServer();
	for (size_t i = 0; i < serverBlocks.size(); ++i) {
		
		// std::vector<int>	listenedPorts = this->config_[i].getListen();
		std::vector<int>	listenedPorts = serverBlocks[i].getPorts();
		for (std::vector<int>::iterator it = listenedPorts.begin(); it != listenedPorts.end(); ++it) {
			
			int	port = *it;
			this->portIsConfig_[port].push_back(&serverBlocks[i]);
		}
	}

	// Creates sockets
	for (std::map<int, std::vector<const ServerConfig *> >::iterator it = portIsConfig_.begin(); it != portIsConfig_.end(); ++it) {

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
		if (DEBUG)
			std::cout << YELLOW << "Created socket fd : " << socketFd << std::endl;
		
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
		if (DEBUG)
			std::cout << YELLOW << "Socket fd : " << socketFd << " is bound to port : " << port << std::endl;

		// Make socket listen its port
		status = listen(socketFd, MAX_CONNECTIONS);
		if (status == -1)
			throw SocketListenFailure();
		if (DEBUG)
			std::cout << YELLOW << "Socket fd : " << socketFd << " is listening on port : " << port << std::endl;
		else
			std::cout << GREEN << "Webserv: Listening on port: " << port << std::endl;

		// Filling socketIsPort map
		this->socketIsPort_[socketFd] = port;
	}

	// Prepare data for poll
	for (std::map<int, int>::iterator it = socketIsPort_.begin(); it != socketIsPort_.end(); ++it) {
		addFdPoll(it->first);
	}
}

// Server::~Server() {
	
// 	for (std::map<int, int>::iterator it = this->socketIsPort_.begin(); it != this->socketIsPort_.end(); ++it) {
// 		int status;
// 		int	socketFd = it->first;
// 		status = close(socketFd);
// 		if ((status == -1) && (g_running == 1))
// 			std::cout << "Error: Failed to close fd" << std::endl;
// 		if (g_running == 1)
// 			std::cout << "Closed socket fd : " << socketFd << std::endl;
// 	}
// }

Server::~Server() 
{
    for (std::map<int, int>::iterator it = socketIsPort_.begin(); it != socketIsPort_.end(); ++it)
    {
        if (close(it->first) == -1)
            std::cerr << "Error: Failed to close fd " << it->first << std::endl;
    }
}

// Add fd in poll
void	Server::addFdPoll(int fd) 
{

	if (fd < 0)
		return;
		
	for (size_t i = 0; i < pollFds_.size(); ++i) {
		if (pollFds_[i].fd == fd)
			return;
	}
	
	pollfd	pollFd;

	pollFd.fd = fd;
	pollFd.events = POLLIN; // event we want a notification from
	pollFd.revents = 0;
	this->pollFds_.push_back(pollFd);
	if (DEBUG)
		std::cout << BLUE << "Added fd : " << fd << " to poll" << std::endl;
}

// void	Server::delFdPoll(int fd) {
	
// 	for (std::vector<pollfd>::iterator it = this->pollFds_.begin(); it != this->pollFds_.end(); ++it) {
// 		if (it->fd == fd) {
// 			this->pollFds_.erase(it);
// 			std::cout << "Deleted fd : " << fd << " to poll" << std::endl;
// 			break ;
// 		}
// 	}
// }

void	Server::delFdPoll(int fd) 
{
    for (size_t i = 0; i < pollFds_.size(); ++i) {
        if (pollFds_[i].fd == fd) {
            pollFds_[i] = pollFds_.back();
            pollFds_.pop_back();
			if (DEBUG)
				std::cout << BLUE << "Deleted fd : " << fd << " to poll" << std::endl;
            return;
        }
    }
}

int		Server::acceptClient(int fd) {

	sockaddr_storage	clientAddress;
	socklen_t			clientAddressLen = sizeof(clientAddress);

	int clientFd = accept(fd, (struct sockaddr *)&clientAddress, &clientAddressLen);
	if (clientFd == -1)
		throw AcceptFailure();

	// Make client socket non blocking
	int status = fcntl(clientFd, F_SETFL, O_NONBLOCK);
	if (status == -1)
		throw FcntlFailure();

	int	port = this->socketIsPort_[fd];
	if (DEBUG) {
		std::cout << CYAN << "New connection in port : " << port << std::endl;
		std::cout << CYAN << "Created client fd : " << clientFd << " connected on port : " << port << std::endl;
	}
	return (clientFd);
}

// int		Server::acceptClient(int fd) 
// {

// 	sockaddr_storage	clientAddress;
// 	socklen_t			clientAddressLen = sizeof(clientAddress);
// 	int clientFd;

// 	while((clientFd = accept(fd, (struct sockaddr *)&clientAddress, &clientAddressLen)))
// 	{
// 		if (fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1)
// 		{
// 			close(clientFd);
// 			throw FcntlFailure();
// 		}
// 		int port = this->socketIsPort_[fd];
// 		std::cout << "New connection on port: " << port << ", client fd: " << clientFd << std::endl;
// 		return clientFd;
// 	}
// 	if (errno == EAGAIN || errno == EWOULDBLOCK)
// 		return (-1);
// 	throw AcceptFailure();
// }

// void	Server::closeClient(int clientFd) {
	
// 	int status = close(clientFd);
// 	if (status == -1)
// 		throw CloseFailure();
// 	std::cout << "Closed socket fd : " << clientFd << std::endl;
// }

void	Server::closeClient(int clientFd) 
{
	delFdPoll(clientFd);
	if (close(clientFd) == -1)
		throw CloseFailure();
	if (DEBUG)
		std::cout << YELLOW << "Closed socket fd : " << clientFd << std::endl;
}


ResolvedConfig Server::findResolved(Client *client) {
	
	Request			request = client->getRequestParsed();

	// Find correct server block
	ServerConfig	const *serverBlock = config_.findServer(client->getPort());
	LocationConfig	const *location = serverBlock->findLocation(request.getUri());
	return (ConfigResolver::resolve(*serverBlock, location));
}



void	Server::handleResponse(Client *client) {
	
	int			clientFd		= client->getFd();
	size_t		clientBytesSent = client->getBytesSent();
	std::string	response		= client->getResponse();

	// Sending response to client
	int	bytes_sent = send(client->getFd(), response.c_str() + client->getBytesSent(), response.size() - client->getBytesSent(), 0);
	if (bytes_sent == -1)
		throw SendFailure();
	if (DEBUG)
		std::cout << CYAN << "Sent " << bytes_sent << " bytes to client fd : " << clientFd << std::endl;

	// Counting bytes sent
	if (bytes_sent > 0)
		client->setBytesSent(clientBytesSent + bytes_sent);
	
	// Client received complete response
	if (client->getBytesSent() == response.size()) 
	{
		removeClient(clientFd);
		// closeClient(clientFd);
		// delFdPoll(clientFd);
		// delete clients_[clientFd];
		// clients_.erase(clientFd);
		if (DEBUG)
			std::cout << CYAN << "Delete Client Fd : " << clientFd << std::endl;
		// else {
		size_t pos = response.find("\r\n");
		std::cout << MAGENTA << "Webserv: Response: " << response.substr(0, pos) << std::endl;
		// }
	}
}

void	Server::parseRequest(Client *client) {

	std::string	raw = client->getRequestRaw();
	Request		parsedRequest(raw);

	// if (DEBUG)
		// std::cout << "Request : " << raw << std::endl;
	// else {
		size_t pos = raw.find("\r\n");
		std::cout << CYAN << "Webserv: Request : " << raw.substr(0, pos) << std::endl;
	// }
	client->setRequestParsed(parsedRequest);
}

bool	Server::isCGI(Client *client, ResolvedConfig &config) {
	
	Request 							request = client->getRequestParsed();
	std::map<std::string, std::string>	cgi = config.CGI_;
	std::string							cgiType = request.getCGI();

	std::map<std::string, std::string>::iterator pos = cgi.find(cgiType);
	if (pos != cgi.end())
		return (true);
	return (false);
}

bool	Server::createResponse(Client *client, ResolvedConfig &resolvedConfig) {
	
	Request			request = client->getRequestParsed();
	Response		response(request, resolvedConfig);

	// Build response
	if (response.getResponse().empty())
		return (false);
	client->setResponse(response.getResponse());
	// if (DEBUG)
		// std::cout << response.getResponse() << std::endl;
	return (true);
}

bool	Server::isRequestComplete(std::string &request) {

	// "\r\n\r\n" is the terminator for a header
	size_t	headerEnd = request.find("\r\n\r\n");
	if (headerEnd == std::string::npos)
		return (false);

	if (request.compare(0, 3, "GET") == 0 || request.compare(0, 6, "DELETE") == 0)
		return (true);

	if (request.compare(0, 4, "POST") == 0) {
		// Find Content-Lenght value to compare with body size
		size_t	pos = request.find("Content-Length:");
		if (pos == std::string::npos)
			return (false);
		
		// "\r\n" is the terminator for a line
		// Search from the pos where we found "Content-Length:"
		size_t	lineEnd = request.find("\r\n", pos);
		if (lineEnd == std::string::npos)
			return (false);
		// 15 is len of "Content-Length:"
		// (pos + 15) is the pos after "Content-Length:"
		// lineEnd - (pos + 15) is the pos before "\r\n"
		int contentLength = atoi(request.substr(pos + 15, lineEnd - (pos + 15)).c_str());
		// Positions sums to request size, request is complete
		// headerEnd + 4 = Header lenght, 4 = "\r\n\r\n"
		if (request.size() >= headerEnd + 4 + contentLength)
			return (true);
	}

	return (false);
}

void	Server::handleRequest(Client *client, pollfd &pollFd) {
	
	// if (DEBUG)
		// std::cout << "Handle request fd : " << pollFd.fd << std::endl;
	
	char	buffer[BUFFER_SIZE];
	int		clientFd = client->getFd();

	// Reading request from client
	int bytes_read = recv(clientFd, buffer, BUFFER_SIZE, 0);
	if (DEBUG)
		std::cout << CYAN << "Read " << bytes_read << " bytes from client fd : " << clientFd << std::endl; 

	// Clean if error or skip if chunked
	if (bytes_read < 0) {
		if (DEBUG)
			std::cout << CYAN << "Client fd : " << clientFd << " closed connection" << std::endl;
		removeClient(clientFd);
		// closeClient(clientFd);
		// delFdPoll(clientFd);
		// delete clients_[clientFd];
		// clients_.erase(clientFd);
		// std::cout << "Delete Client Fd : " << clientFd << std::endl;
		return ;
	}

	// End of request
	else if (bytes_read == 0) {
		if (DEBUG)
			std::cout << "Client fd : " << clientFd << " closed connection" << std::endl;
		removeClient(clientFd);
		// closeClient(clientFd);
		// delFdPoll(clientFd);
		// clients_.erase(clientFd);
		// std::cout << "Delete Client Fd : " << clientFd << std::endl;
		return ;
	}

	// Append bytes read to request until completion
	client->appendRequest(buffer, bytes_read);

	// Request is complete, create a response
	std::string	request = client->getRequestRaw();
	if (isRequestComplete(request)) {
		parseRequest(client);
		ResolvedConfig resolvedConfig = findResolved(client);
		if (isCGI(client, resolvedConfig)) {
			std::cout << GREEN << "Webserv: Handling CGI" << std::endl;
			client->setResponse(CGI::doCGI(client, resolvedConfig));
		}
		else {
			if (!createResponse(client, resolvedConfig)) {
				removeClient(clientFd);
				// closeClient(clientFd);
				// delFdPoll(clientFd);
				// clients_.erase(clientFd);
				// std::cout << "Delete Client Fd : " << clientFd << std::endl;
				return ;
			}
		}
		client->setState(WRITING);
		pollFd.events = POLLOUT;
	}
}

void Server::removeClient(int fd)  {

	if (DEBUG)
   		std::cout << CYAN << "Removing client fd : " << fd << std::endl;

	delFdPoll(fd);
    if (close(fd) == -1)
		throw CloseFailure();
    std::map<int, Client*>::iterator it = clients_.find(fd);
    if (it != clients_.end()) {
        delete it->second;
        clients_.erase(it);
    }
}

void	Server::run() {
	
	// Request loop
	std::cout << GREEN << "Webserv: Ready" << std::endl;
	while (g_running) {

		// Poll
		int status = poll(pollFds_.data(), pollFds_.size(), -1); // -1 makes poll wait until there is an event in a fd
		if (status == -1) {
			if (!g_running)
				shutdown();
			else
				throw PollFailure();
		}
		// Looking through every fds to see in which fd an event occured
		for (size_t i = 0; i < pollFds_.size(); ++i) 
		{

			// Skip fds without event
			if (!(pollFds_[i].revents))
				continue;

			// Fd where an event occured
			int	listeningFd = pollFds_[i].fd;
			
			// Error / Client closes connection from server
			if (pollFds_[i].revents & (POLLHUP | POLLERR | POLLNVAL)) {
				// closeClient(listeningFd);
				// delFdPoll(listeningFd);
				// if (clients_.count(listeningFd)) {
				// 	delete clients_[listeningFd];
				// 	clients_.erase(listeningFd);
				// }
				removeClient(listeningFd);
				i--;
				continue;
			}
			
			// listeningFd is a server socket
			if (socketIsPort_.count(listeningFd)) {
				
				// Accept client connection, leading to creating a socket for client
				int	clientFd = acceptClient(listeningFd);

				// Add client socket fd to poll
				addFdPoll(clientFd);

				// Create a Client object to get track of its request and our response
				clients_[clientFd] = new Client(clientFd, socketIsPort_[listeningFd]);
			}
			// listeningFd is a client socket
			else {
				Client		*client = clients_[listeningFd];
				ClientState	clientState = client->getState();

				if ((pollFds_[i].revents & POLLIN) && (clientState == READING))
					handleRequest(client, pollFds_[i]);

				if ((pollFds_[i].revents & POLLOUT) && (clientState == WRITING))
					handleResponse(client);
			}
		}
	}
}

// Je parcours tous les pollFds en boucle en attendant un event
// S'il y a un event, je regarde d'abord si ne n'est pas un event signalant une erreur ou bien la deconnection d'un client
// Je regarde ensuite si le fd contenant l'event est un socket de serveur ou de client
// Si c'est un socket serveur, je sais que l'event est POLLIN donc,
// j'accepte la connexion du client et je l'ajoute a pollFds
// Si ce n'est pas un socket serveur, alors c'est un socket client
// Je gere donc la requete du client
// 


void Server::shutdown()
{
    // for (size_t i = 0; i < pollFds_.size(); ++i)
	// {
	// 	if (pollFds_[i].fd)
    //     	close(pollFds_[i].fd);
	// }

    // pollFds_.clear();
	// std::cout << std::endl;
	for (std::map<int, Client*>::iterator it = clients_.begin(); it != clients_.end(); ++it) {
		close(it->first);
		delete it->second;
	}
	std::cout << RED << "Webserv: Shutting down" << RESET << std::endl;
}