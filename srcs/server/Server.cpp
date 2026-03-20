/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 15:36:29 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/20 16:28:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Server::Server(ConfigParser const &config) : config_(config), portIsConfig_(), socketIsPort_(), pollFds_(), clients_(), cgiPipes_(), shutdown_(false) {
	
	std::cout << GREEN << "Webserv: Initialization..." << RESET << std::endl;
	// Fills portIsConfig map
	const std::vector<ServerConfig> &serverBlocks = config.getServer();
	for (size_t i = 0; i < serverBlocks.size(); ++i) {
		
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
			std::cout << YELLOW << "Created socket fd : " << socketFd << RESET <<  std::endl;
		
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
		if (status == -1) {
			if (close(socketFd) == -1)
				throw CloseFailure();
			throw SocketBindFailure();
		}
		if (DEBUG)
			std::cout << YELLOW << "Socket fd : " << socketFd << " is bound to port : " << port << RESET << std::endl;

		// Make socket listen its port
		status = listen(socketFd, MAX_CONNECTIONS);
		if (status == -1)
			throw SocketListenFailure();
		if (DEBUG)
			std::cout << YELLOW << "Socket fd : " << socketFd << " is listening on port : " << port << RESET << std::endl;
		else
			std::cout << GREEN << "Webserv: Listening on port: " << port << RESET << std::endl;

		// Filling socketIsPort map
		this->socketIsPort_[socketFd] = port;
	}

	// Prepare data for poll
	for (std::map<int, int>::iterator it = socketIsPort_.begin(); it != socketIsPort_.end(); ++it) {
		addFdPoll(it->first);
	}
}

Server::~Server() {
    for (std::map<int, int>::iterator it = socketIsPort_.begin(); it != socketIsPort_.end(); ++it)
    {
        if (close(it->first) == -1)
            std::cerr << "Error: Failed to close fd " << it->first << std::endl;
    }
}

// Add fd in poll
void	Server::addFdPoll(int fd) {

	pollfd	pollFd;

	for (size_t i = 0; i < pollFds_.size(); ++i) {
		if (pollFds_[i].fd == fd)
			return;
	}
	pollFd.fd = fd;
	pollFd.events = POLLIN; // event we want a notification from
	pollFd.revents = 0;
	this->pollFds_.push_back(pollFd);
	if (DEBUG)
		std::cout << BLUE << "Added fd : " << fd << " to poll" << RESET << std::endl;
}

void	Server::delFdPoll(int fd) {
    for (size_t i = 0; i < pollFds_.size(); ++i) {
        if (pollFds_[i].fd == fd) {
            pollFds_[i] = pollFds_.back();
            pollFds_.pop_back();
			if (DEBUG)
				std::cout << BLUE << "Deleted fd : " << fd << " to poll" << RESET << std::endl;
            return;
        }
    }
}

void	Server::setEventPoll(int fd, int event) {
	for (size_t i = 0; i < pollFds_.size(); ++i) {
		if (pollFds_[i].fd == fd) {
			pollFds_[i].events = event;
			return ;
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
		std::cout << CYAN << "New connection in port : " << port << RESET << std::endl;
		std::cout << CYAN << "Created client fd : " << clientFd << " connected on port : " << port << RESET << std::endl;
	}
	return (clientFd);
}

void	Server::closeClient(int clientFd) {
	delFdPoll(clientFd);
	if (close(clientFd) == -1)
		throw CloseFailure();
	if (DEBUG)
		std::cout << YELLOW << "Closed socket fd : " << clientFd << RESET << std::endl;
}

ResolvedConfig Server::findResolved(Client *client) {
	
	Request			request = client->getRequestParsed();

	// Find correct server block
	ServerConfig	const *serverBlock = config_.findServer(client->getPort());
	LocationConfig	const *location = serverBlock->findLocation(request.getLocationPath());

	return (ConfigResolver::resolve(*serverBlock, location));
}

void	Server::handleResponse(Client *client) {
	
	int			clientFd		= client->getFd();
	size_t		clientBytesSent = client->getBytesSent();
	std::string	response		= client->getResponse();

	if (DEBUG)
		std::cout << RESET << "Response :" << response << RESET << std::endl;
	
	// Sending response to client
	int	bytes_sent = send(client->getFd(), response.c_str() + client->getBytesSent(), response.size() - client->getBytesSent(), 0);
	if (bytes_sent == -1) {
		CGI::deleteCGI(client);
		removeClient(clientFd);
		throw SendFailure();
	}

	if (DEBUG)
		std::cout << CYAN << "Sent " << bytes_sent << " bytes to client fd : " << clientFd << RESET << std::endl;

	// Counting bytes sent
	if (bytes_sent > 0)
		client->setBytesSent(clientBytesSent + bytes_sent);

	// Client received complete response
	if (bytes_sent == 0 || client->getBytesSent() == response.size()) 
	{
		removeClient(clientFd);
		if (DEBUG)
			std::cout << CYAN << "Delete Client Fd : " << clientFd << RESET << std::endl;
		size_t pos = response.find("\r\n");
		std::cout << MAGENTA << "Webserv: Response: " << response.substr(0, pos) << RESET << std::endl;
	}
}

void	Server::parseRequest(Client *client) {

	std::string	raw = client->getRequestRaw();
	Request		parsedRequest(raw);

	if (DEBUG)
		std::cout << RESET << "Request : " << raw << RESET << std::endl;
	else {
		size_t pos = raw.find("\r\n");
		std::cout << CYAN << "Webserv: Request : " << raw.substr(0, pos) << RESET << std::endl;
	}
	client->setRequestParsed(parsedRequest);
}

void	Server::checkCGITimeout() {

    time_t now = time(NULL);
    for (std::map<int, Client*>::iterator it = clients_.begin(); it != clients_.end(); ++it) {

        Client *client = it->second;
        CGIdata *cgi = client->getCGI();

        if (!cgi)
            continue;
        if (now - cgi->getStartTime() > CGI_TIMEOUT) {
			CGI::deleteCGI(client);
		
            std::string version = client->getRequestParsed().getVersion();
			ResolvedConfig config = findResolved(client);
            client->setResponse(sendError(504, config, version));

            client->setState(WRITING);
            setEventPoll(client->getFd(), POLLOUT);
        }
    }
}

bool	Server::isCGI(Client *client, ResolvedConfig &config) {
	
	Request 							request = client->getRequestParsed();
	std::map<std::string, std::string>	cgi 	= config.CGI_;
	std::string							cgiType = request.getCGI();

	std::map<std::string, std::string>::iterator pos = cgi.find(cgiType);
	if (pos != cgi.end())
		return (true);
	return (false);
}

void	Server::handleCGI(Client *client, ResolvedConfig &config) {
	
	// Error checks
	if (CGI::checkCGI(client, config)) {
		client->setState(WRITING);
		setEventPoll(client->getFd(), POLLOUT);
		return ;
	}
	// Create pipes for CGI and exec
	CGI::initCGI(client, *this);
	// Perform CGI
	CGI::doCGI(client, config);

	// Make CGI pipe fd refer to a client
	CGIdata	*cgi = client->getCGI();
	cgiPipes_[cgi->getParentWrite()] = client;
	cgiPipes_[cgi->getChildRead()] = client;
	
	// Changing event for fd
	setEventPoll(cgi->getParentWrite(), POLLOUT);
}

void	Server::handleCGIWrite(Client *client, int fd) {

	Request		request = client->getRequestParsed();
	std::string	body	= request.getBody();
	CGIdata		*cgi	= client->getCGI();

	int status = write(fd, body.c_str(), body.size());
	if (status == -1) {
		CGI::deleteCGI(client);
		removeClient(client->getFd());
		throw WriteFailure();
	}
	else if (status == 0 || status > 0) {
		delFdPoll(fd);
		cgiPipes_.erase(fd);
		status = close(fd);
		if (status == -1) {
			removeClient(client->getFd());
			throw CloseFailure();
		}
		cgi->setParentWrite(-1);
		client->setState(CGI_READING);
		setEventPoll(cgi->getChildRead(), POLLIN);
	}
}

void Server::handleCGIRead(Client *client, int fd) {

    char     buffer[BUFFER_SIZE];
    CGIdata *cgi     = client->getCGI();
    Request  request = client->getRequestParsed();

    int bytesRead = read(fd, buffer, BUFFER_SIZE);
    if (bytesRead > 0) {
        cgi->appendResponse(buffer, bytesRead);
        return;
    }
    else if (bytesRead == 0) {
        waitpid(cgi->getPid(), NULL, WNOHANG);
        std::string response = cgi->getResponse();
        std::string version  = request.getVersion();
		if (request.getMethod() == "POST")
        	client->setResponse(CGI::buildCGIResponse(version, 201, response));
		else if (request.getMethod() == "DELETE")
	        client->setResponse(CGI::buildCGIResponse(version, 204, response));
		else
       		client->setResponse(CGI::buildCGIResponse(version, 200, response));
		cgi->clearResponse();

        delFdPoll(fd);
        cgiPipes_.erase(fd);
        if (close(fd) == -1) {
            removeClient(client->getFd());
            throw CloseFailure();
        }

        cgi->setChildRead(-1);
        client->setState(WRITING);
        setEventPoll(client->getFd(), POLLOUT);
    }
    else if (bytesRead == -1) {
        CGI::deleteCGI(client);
        removeClient(client->getFd());
        throw ReadFailure();
    }
}

bool	Server::createResponse(Client *client, ResolvedConfig &resolvedConfig) {
	
	Request			request = client->getRequestParsed();
	Response		response(request, resolvedConfig);

	// Build response
	if (response.getResponse().empty())
		return (false);
	client->setResponse(response.getResponse());
	return (true);
}

bool	Server::isRequestComplete(std::string &request) {

	// "\r\n\r\n" is the terminator for a header
	size_t	headerEnd = request.find("\r\n\r\n");
	if (headerEnd == std::string::npos)
		return (false);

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
	else
		return (true);

	return (false);
}

void	Server::handleRequest(Client *client, pollfd &pollFd) {
		
	char	buffer[BUFFER_SIZE];
	int		clientFd = client->getFd();

	// Reading request from client
	int bytes_read = recv(clientFd, buffer, BUFFER_SIZE, 0);
	if (DEBUG)
		std::cout << CYAN << "Read " << bytes_read << " bytes from client fd : " << clientFd << RESET << std::endl; 

	// Clean if error or skip if chunked
	if (bytes_read == -1) {
		if (DEBUG)
			std::cout << CYAN << "Client fd : " << clientFd << " closed connection" << RESET << std::endl;
		removeClient(clientFd);
		return ;
	}

	// End of request
	else if (bytes_read == 0) {
		if (DEBUG)
			std::cout << "Client fd : " << clientFd << " closed connection" << RESET << std::endl;
		removeClient(clientFd);
		return ;
	}

	// Append bytes read to request until completion
	client->appendRequest(buffer, bytes_read);

	// Request is complete, create a response
	std::string	request = client->getRequestRaw();
	if (isRequestComplete(request)) {
		parseRequest(client);
		ResolvedConfig resolvedConfig = findResolved(client);
		if (DEBUG)
			ConfigResolver::print(resolvedConfig);
		if (isCGI(client, resolvedConfig)) {
			std::cout << GREEN << "Webserv: Handling CGI" << RESET << std::endl;
			handleCGI(client, resolvedConfig);
			return ;
		}
		else {
			if (!createResponse(client, resolvedConfig)) {
				removeClient(clientFd);
				return ;
			}
		}
		client->setState(WRITING);
		pollFd.events = POLLOUT;
	}
}

void Server::removeClient(int fd)  {

	if (DEBUG)
   		std::cout << CYAN << "Removing client fd : " << fd << RESET << std::endl;

	delFdPoll(fd);
    if (close(fd) == -1)
		throw CloseFailure();
    std::map<int, Client*>::iterator it = clients_.find(fd);
    if (it != clients_.end()) {
		if (clients_[fd]->getCGI() != NULL)
			delete clients_[fd]->getCGI();
        delete it->second;
        clients_.erase(it);
    }
}

void Server::run() {

	// Request loop
    std::cout << GREEN << "Webserv: Ready" << RESET << std::endl;
    while (g_running) {

		// Check for any timeouts
        checkCGITimeout();

		// Poll
        int status = poll(pollFds_.data(), pollFds_.size(), -1);
        if (status == -1) {
            if (!g_running)
                shutdown();
            else
                throw PollFailure();
        }

		// Looking through every fds to see in which fd an event occured
        size_t i = 0;
        while (i < pollFds_.size()) {

            struct pollfd current = pollFds_[i];
			// Skip fds without event 
            if (!current.revents) {
                i++;
                continue;
            }

			// Fd where an event occured
            int fd = current.fd;

            // Error / Client closes connection from server
            if (current.revents & (POLLHUP | POLLERR | POLLNVAL)) {
				
                if (clients_.count(fd) && !cgiPipes_.count(fd)) {
                    if (clients_[fd]->getCGI())
                        CGI::deleteCGI(clients_[fd]);
                    removeClient(fd);
                    continue ;
                }

                if (cgiPipes_.count(fd) && cgiPipes_[fd] == NULL) {
                    delFdPoll(fd);
                    cgiPipes_.erase(fd);
                    continue ;
                }
                i++;
                continue ;
            }
            // Fd is a server socket
            if (socketIsPort_.count(fd)) {

				// Accept client connection, leading to creating a socket for client
                int clientFd = acceptClient(fd);

				// Add client socket fd to poll
                addFdPoll(clientFd);

				// Create a Client object to get track of its request and our response
                clients_[clientFd] = new Client(clientFd, socketIsPort_[fd]);

                i++;
                continue;
            }
            // Fd is a pipe
            if (cgiPipes_.count(fd)) {

                Client *client = cgiPipes_[fd];
                if (!client) {
                    delFdPoll(fd);
                    cgiPipes_.erase(fd);
                    continue;
                }

                ClientState state = client->getState();
                if ((current.revents & POLLOUT) && state == CGI_WRITING)
                    handleCGIWrite(client, fd);

                else if ((current.revents & (POLLIN | POLLHUP)) && state == CGI_READING)
                    handleCGIRead(client, fd);

				if (!client->getResponse().empty())
                	i++;
                continue;
            }
            // Fd is a client
            if (clients_.count(fd)) {

                Client *client = clients_[fd];
                if (!client) {
                    i++;
                    continue;
                }

                ClientState state = client->getState();
                if ((current.revents & POLLIN) && state == READING)
                    handleRequest(client, pollFds_[i]);

                else if ((current.revents & POLLOUT) && state == WRITING)
                    handleResponse(client);

                i++;
                continue;
            }
            i++;
        }
    }
	shutdown();
}

void Server::shutdown() {

	if (shutdown_)
		return ;

	shutdown_ = true;
    for (std::map<int, Client*>::iterator it = clients_.begin(); it != clients_.end(); ++it) {
        Client *client = it->second;
        if (!client) 
            continue;

        CGIdata *cgi = client->getCGI();
        if (cgi) {

			if (cgi->getParentRead() != -1) {
				if (close(cgi->getParentRead()) == -1)
					throw CloseFailure();
			}
			if (cgi->getParentWrite() != -1) {
				if (close(cgi->getParentWrite()) == -1)
					throw CloseFailure();
			}
			if (cgi->getChildRead() != -1) {
				if (close(cgi->getChildRead()) == -1)
					throw CloseFailure();
			}
			if (cgi->getChildWrite() != -1) {
				if (close(cgi->getChildWrite()) == -1)
					throw CloseFailure();
			}
            if (cgi->getPid() > 0) {
                kill(cgi->getPid(), SIGKILL);
                waitpid(cgi->getPid(), NULL, 0);
            }

            delete cgi;
            client->setCGI(NULL);
        }

        if (close(it->first) == -1)
			throw CloseFailure();
        delete client;
    }
    clients_.clear();	
    cgiPipes_.clear();
    pollFds_.clear();

	std::cout << std::endl;
    std::cout << RED << "Webserv: Shutting down" << RESET << std::endl;
}

// Je parcours tous les pollFds en boucle en attendant un event
// S'il y a un event, je regarde d'abord si ne n'est pas un event signalant une erreur ou bien la deconnection d'un client
// Je regarde ensuite si le fd contenant l'event est un socket de serveur ou de client
// Si c'est un socket serveur, je sais que l'event est POLLIN donc,
// j'accepte la connexion du client et je l'ajoute a pollFds
// Si ce n'est pas un socket serveur, alors c'est un socket client
// Je gere donc la requete du client
// Et lui renvoit une reponse adequate
