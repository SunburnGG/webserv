/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Config.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 11:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/18 12:01:01 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

class Config
{
	private:
    
		// std::vector<Server> servers_;
        std::vector<std::string> tokens_;

	public:
		Config(const std::string &filename);
		Config(Config const &other);
		Config	&operator=(Config const &other);
		~Config();
		
		// const std::vector<ServerConfig> &getServer() const;
		// const Server *findServer(int port, std::string const &host) const;
        
        const std::vector<std::string> getTokens(void) const;
        void    run();
};

// class	Config 
// {

// 	public:
// 		Config();
// 		Config(Config const &other);
// 		Config	&operator=(Config const &other);
// 		~Config();

// 		bool		getAllowGET() const;
// 		bool		getAllowPOST() const;
// 		bool		getAllowDELETE() const;
// 		Location	getLocations() const;
// 		std::map<std::string, std::string>	getDirectives() const;		

// 	private:
// 		bool const		allowGET_;
// 		bool const		allowPOST_;
// 		bool const		allowDELETE_;
// 		Location const	locations_;
// 		std::map<std::string, std::string>	directives_;		
// };