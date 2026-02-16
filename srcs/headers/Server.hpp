/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 14:06:47 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <map>
#include <string>
#include <vector>

class Location
{
	public:
		Location();
		Location(Location const &other);
		Location	&operator=(Location const &other);
		~Location();

	private:
		std::map<std::string, std::string>	locations_;
};

class	Config {

	public:
		Config();
		Config(Config const &other);
		Config	&operator=(Config const &other);
		~Config();

		bool		getAllowGET() const;
		bool		getAllowPOST() const;
		bool		getAllowDELETE() const;
		Location	getLocations() const;
		std::map<std::string, std::string>	getDirectives() const;		

	private:
		bool const		allowGET_;
		bool const		allowPOST_;
		bool const		allowDELETE_;
		Location const	locations_;
		std::map<std::string, std::string>	directives_;		
};

class Server
{
	public:
		Server(Config const &config);
		Server();
		Server(Server const &other);
		Server	&operator=(Server const &other);
		~Server();

		bool		getAllowGET() const;
		bool		getAllowPOST() const;
		bool		getAllowDELETE() const;
		Location	getLocations() const;
		std::map<std::string, std::string>	getDirectives() const;

		void	handleRequest(std::string const &request);

	private:
		Config	config_;
};
