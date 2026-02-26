/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 14:18:31 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVERCONFIG_HPP
# define SERVERCONFIG_HPP

# include "LocationConfig.hpp"

class ServerConfig
{
	private:
	
		size_t max_size_body_;
		
		std::string root_;
		std::vector<int> ports_;
		std::vector<std::string> index_files_;
		std::map<int, std::string> error_page_;
		std::vector<LocationConfig> locations_;
	
	public:

		ServerConfig();
		ServerConfig(ServerConfig const &other);
		ServerConfig &operator=(ServerConfig const &other);
		~ServerConfig();

//---------------------------------------------------------------------------
		
		size_t getMaxSizeBody() const;
		
		const std::string &getRoot() const;
		const std::vector<LocationConfig> &getLocations() const;
		const std::vector<int> &getPorts() const;
		const std::map<int, std::string> &getErrorPage() const;
		const std::vector<std::string> &getIndexFiles() const;

//-----------------------------------------------------------------------------

		void	setRoot(std::string const &root);
		void	setMaxSizeBody(std::string const max_size_body);
		void	addLocation(LocationConfig const &location);
		void	addListen(std::string const &port);
		void 	addErrorPage(const std::string &code, const std::string &path);
		void	addIndexFiles(std::string const &index_file);
		
//--------------------------------------------------------------------------------

		const	LocationConfig *findLocation(std::string const &uri) const;
		
		void	validateServer() const;
		bool 	listenOn(int port) const;

		void	print() const;

		
};

#endif
