/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigParser.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 11:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/26 14:16:34 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIGPARSER_HPP
# define CONFIGPARSER_HPP

# include "ServerConfig.hpp"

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
        

		
		void printServers() const;


		ServerConfig *findServer(int port)
		{
			for (size_t i = 0; i < servers_.size(); ++i)
			{
				if (servers_[i].listenOn(port))
					return (&servers_[i]);
			}
			// return (NULL);
			throw std::runtime_error("No matching server found in config file");
		}
};

#endif
