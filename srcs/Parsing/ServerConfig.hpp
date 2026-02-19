/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/19 16:29:01 by mlaurent         ###   ########.fr       */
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
		std::map<int, std::string> error_page_;

		std::vector<std::string> index_files_;
	
	public:

		ServerConfig();
		ServerConfig(ServerConfig const &other);
		ServerConfig &operator=(ServerConfig const &other);
		~ServerConfig();

//---------------------------------------------------------------------------
		
		const std::string &getRoot() const;
		size_t getMaxSizeBody() const;
		const std::vector<LocationConfig> &getLocations() const;
		const std::vector<int> &getListen() const;
		const std::map<int,std::string> &getErrorPage() const;

		const std::vector<std::string> &getIndexFiles() const;

//-----------------------------------------------------------------------------

		void	setRoot(std::string const &root);
		void	setMaxSizeBody(size_t const max_size_body);
		void	addLocation(LocationConfig const &location);
		void	addListen(std::string const &port);
		void	setErrorPage(std::map<int, std::string> const &error_page);

		void	addIndexFiles(std::string const &index_file);
		// const LocationConfig *findLocation(std::string const &uri) const;
		
};
