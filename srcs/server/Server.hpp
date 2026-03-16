/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/03/16 14:25:07 by dkittaya         ###   ########.fr       */
=======
/*   Updated: 2026/03/16 14:55:43 by dkittaya         ###   ########.fr       */
>>>>>>> a62c849
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "../Parsing/ConfigParser.hpp"
# include "../Parsing/ConfigResolver.hpp"
# include "../Parsing/LocationConfig.hpp"
# include "../Parsing/ServerConfig.hpp"
# include "../client/Client.hpp"
# include "../request/Request.hpp"
# include "../response/Response.hpp"
# include "../CGI/CGI.hpp"
# include "../CGI/CGIdata.hpp"
# include <iostream>
# include <exception>
# include <map>
# include <vector>
# include <string>
# include <arpa/inet.h>
# include <netinet/in.h>
# include <sys/socket.h>
# include <fcntl.h>
# include <poll.h>
# include <string.h>
# include <unistd.h>
# include <stdlib.h>
# include <signal.h>

# define MAX_CONNECTIONS 10
# define BUFFER_SIZE 4096
# define CGI_TIMEOUT 5
# define DEBUG 1

# define RESET   "\033[0m"
# define RED     "\033[0;31m"
# define GREEN   "\033[1;32m"
# define LGREEN	 "\033[0;32m"
# define YELLOW  "\033[0;33m"
# define BLUE    "\033[0;34m"
# define CYAN    "\033[0;36m"
# define MAGENTA "\033[0;35m"

extern volatile sig_atomic_t g_running;

class Client;

// Server va creer les sockets, bind, listen, accept...
class Server
{
	public:
		Server(ConfigParser const &config);
		~Server();

		void	run();

		std::map<int, std::vector<const ServerConfig *> >	const &getPortIsConfig() const { return(this->portIsConfig_); };
		std::map<int, int>									const &getSocketIsPort() const { return(this->socketIsPort_); };

		void	addFdPoll(int fd);
		void	delFdPoll(int fd);
		void	setEventPoll(int fd, int event);
		int		acceptClient(int fd);
		void	closeClient(int clientFd);

		class SocketCreateFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Socket: Failed to create");
				}
		};

		class SocketBindFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Socket: Failed to bind");
				}
		};
		
		class SocketListenFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Socket: Failed to listen");
				}
		};

		class SocketAcceptFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Socket: Failed to accept");
				}
		};

		class CloseFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to close");
				}
		};

		class FcntlFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to fcntl");
				}
		};

		class SetSockOptFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to setsockopt");
				}
		};

		class PollFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to poll");
				}
		};		

		class AcceptFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to accept");
				}
		};	

		class SendFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to send");
				}
		};	

		class WriteFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to write");
				}
		};

		class ReadFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Failed to read");
				}
		};			

	private:
		Server();
		Server(Server const &other);
		Server	&operator=(Server const &other);

		void	removeClient(int fd);
		void	shutdown(void);
		
		void	handleRequest(Client *client, pollfd &pollFd);
		bool	isRequestComplete(std::string &request);
		void	parseRequest(Client *client);

		void	handleResponse(Client *client);
		bool	createResponse(Client *client, ResolvedConfig &resolvedConfig);
		
		bool	isCGI(Client *client, ResolvedConfig &config);
		void	handleCGI(Client *client, ResolvedConfig &config);
		void	handleCGIRead(Client *client, int fd);
		void	handleCGIWrite(Client *client, int fd);
		void	checkCGITimeout(void);

		ResolvedConfig	findResolved(Client *client);

		ConfigParser								config_;		// 1 node per server block
		std::map<int, std::vector<const ServerConfig *> >	portIsConfig_;	// key=port, value=config
		std::map<int, int>							socketIsPort_;	// key=socketFd, value=port
		std::vector<pollfd>							pollFds_;
		std::map<int, Client *>						clients_;		// key=clientFd, value=client
		std::map<int, Client *>						cgiPipes_;		// key=pipeFd, value=client
};		

#endif
