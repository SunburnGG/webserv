/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/09 02:10:26 by dkittaya         ###   ########.fr       */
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
# define DEBUG 0

# define RESET   "\033[0m"
# define RED     "\033[0;31m"
# define GREEN   "\033[1;32m"
# define LGREEN	 "\033[0;32m"
# define YELLOW  "\033[0;33m"
# define BLUE    "\033[0;34m"
# define CYAN    "\033[0;36m"
# define MAGENTA "\033[0;35m"

extern volatile sig_atomic_t g_running;

// ServerConfig sert juste de stockage pour la data
// class ServerConfig {

// 	public:
// 		ServerConfig(std::vector<int> &listen) { this->listen_ = listen; };
// 		ServerConfig(ServerConfig const &other) { if (this != &other){*this = other;} };
// 		ServerConfig	&operator=(ServerConfig const &other) { if (this != &other){this->listen_ = other.listen_;} return(*this); };
// 		~ServerConfig() {};

// 		std::vector<int> const	&getListen() const { return(this->listen_); };
// 		void					setListen(std::vector<int> &listen) { this->listen_ = listen; };

// 	private:
// 		ServerConfig();

// 		std::vector<int> listen_;
// 		// std::string server_name_;
// 		// std::string root_;
// 		// size_t max_size_;
// 		// std::vector<Location> locations_;
// 		// std::map<int, std::string> error_pages_;
// };

// // Config va faire le parsing pour creer un objet ServerConfig par "server bloc"
// class Config {
	
// 	public:
// 		Config();
// 		Config(std::string &path);
// 		Config(Config const &other);
// 		Config	&operator=(Config const &other);
// 		~Config();

// 		std::vector<ServerConfig> const	&getServerConfig() const { return(this->serverConfig_); };
	
// 		// const std::vector<ServerConfig> &getServer() const;
	
// 	private:

// 		std::vector<ServerConfig>	serverConfig_;
		
// };

// Server va creer les sockets, bind, listen, accept...
class Server
{
	public:
		Server(ConfigParser const &config);
		~Server();

		void	run();
		
		std::map<int, std::vector<const ServerConfig *> > const	&getPortIsConfig() const { return(this->portIsConfig_); };
		std::map<int, int> const							&getSocketIsPort() const { return(this->socketIsPort_); };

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

	private:
		Server();
		Server(Server const &other);
		Server	&operator=(Server const &other);

		void	removeClient(int fd);
		void	shutdown(void);

		void	addFdPoll(int fd);
		void	delFdPoll(int fd);
		int		acceptClient(int fd);
		void	closeClient(int clientFd);
			
		void	handleRequest(Client *client, pollfd &pollFd);
		bool	isRequestComplete(std::string &request);
		void	parseRequest(Client *client);

		void	handleResponse(Client *client);
		bool	createResponse(Client *client, ResolvedConfig &resolvedConfig);
		bool	isCGI(Client *client, ResolvedConfig &config);

		ResolvedConfig	findResolved(Client *client);

		ConfigParser								config_;		// 1 node per server block
		std::map<int, std::vector<const ServerConfig *> >	portIsConfig_;	// key=port, value=config
		std::map<int, int>							socketIsPort_;	// key=socketFd, value=port
		std::vector<pollfd>							pollFds_;
		std::map<int, Client *>						clients_;		// key=clientFd, value=clientRequestData
};

#endif
