/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 01:06:32 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "../client/Client.hpp"
# include <iostream>
# include <exception>
# include <map>
# include <vector>
# include <arpa/inet.h>
# include <netinet/in.h>
# include <sys/socket.h>
# include <fcntl.h>
# include <string.h>
# include <unistd.h>

# define MAX_CONNECTIONS 10

// ServerConfig sert juste de stockage pour la data
class ServerConfig {

	public:
		ServerConfig() {};
		ServerConfig(std::vector<int> &listen) { this->listen_ = listen; };
		~ServerConfig() {};

		std::vector<int>	getListen() const { return(this->listen_); };
		void				setListen(std::vector<int> &listen) { this->listen_ = listen; };

	private:
		std::vector<int> listen_;
		// std::string server_name_;
		// std::string root_;
		// size_t max_size_;
		// std::vector<Location> locations_;
		// std::map<int, std::string> error_pages_;
};

// Config va faire le parsing pour creer un objet ServerConfig par "server bloc"
class Config {
	
	public:
		Config();
		~Config();

		std::vector<ServerConfig>	getServerConfig() const { return(this->serverConfig_); };
	
		// const std::vector<ServerConfig> &getServer() const;
	
	private:
		std::vector<ServerConfig>	serverConfig_;
		
};

// Server va creer les sockets, bind, listen, accept...
class Server
{
	public:
		Server();
		Server(Config &config);
		~Server();

		void	run();
		std::map<int, std::vector<ServerConfig *> > const	&getPortIsConfig() const { return(this->portIsConfig_); };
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
					return ("Error: close failed");
				}
		};

		class FcntlFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: fcntl failed");
				}
		};

		class SetSockOptFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: setsockopt failed");
				}
		};

	private:
		std::vector<Client *>						clients_;
		std::vector<ServerConfig>					config_;		// 1 node per server block
		std::map<int, std::vector<ServerConfig *> >	portIsConfig_;	// key=port, value=config
		std::map<int, int>							socketIsPort_;	// key=socketFd, value=port
};

#endif
