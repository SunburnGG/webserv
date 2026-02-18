/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 15:42:05 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "LocationConfig.hpp"

class ServerConfig
{
	private:
	
		std::string root_;
		size_t max_size_body_;
		std::vector<LocationConfig> locations_;
		std::vector<int> listen_;
		std::map<int, std::string> error_pages_;
	
	public:

		ServerConfig();
		ServerConfig(ServerConfig const &other);
		ServerConfig &operator=(ServerConfig const &other);
		~ServerConfig();

		const std::string &getRoot() const;
		const size_t getMaxSizeBody() const;
		const std::vector<LocationConfig> &getLocations() const;
		const std::vector<int> &getListen() const;
		const std::map<int,std::string> &getErrorPages() const;

		void	setRoot(std::string const &root);
		void	setMaxSizeBody(size_t const max_size_body);
		void	addLocation(LocationConfig const &location);
		void	addListen(std::string const &port);

		const LocationConfig *findLocation(std::string const &uri) const;
		
};


// class Server
// {
// 	public:
// 		Server(Config const &config);
// 		Server();
// 		Server(Server const &other);
// 		Server	&operator=(Server const &other);
// 		~Server();

// 		bool		getAllowGET() const;
// 		bool		getAllowPOST() const;
// 		bool		getAllowDELETE() const;
// 		Location	getLocations() const;
// 		std::map<std::string, std::string>	getDirectives() const;

// 		void	handleRequest(std::string const &request);

// 	private:
// 		Config	config_;
// };



