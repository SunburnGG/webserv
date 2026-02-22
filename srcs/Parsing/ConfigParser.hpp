/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigParser.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 11:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/22 18:06:37 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerConfig.hpp"

class ConfigParser
{
	private:
	
		std::string filename_;
    	std::vector<std::string> tokens_;
		std::vector<ServerConfig> servers_;
        size_t current_token_;

		void	file_to_tokens();
		void    validate_braces() const;
		void 	validate_blocks() const;
		void	parse_tokens(void);
		
		const std::string &GetCurrentToken() const;
		
		std::string collectToken();
		void 	expect(const std::string &token); 
		
		
		ServerConfig parse_server(void);
		LocationConfig parse_location(void);
		void parse_location_directive(LocationConfig &location);
		
		
	public:
		ConfigParser(const std::string &filename);
		ConfigParser(ConfigParser const &other);
		ConfigParser &operator=(ConfigParser const &other);
		~ConfigParser();
		
		const std::vector<std::string> &getTokens(void) const;
		const std::vector<ServerConfig> &getServer() const;
        
		// const Server *findServer(int port, std::string const &host) const;
		
		void printServers() const;
};