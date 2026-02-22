/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:27 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/22 16:25:23 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "LocationConfig.hpp"

class ServerConfig
{
	private:
	
		std::string root_;
		size_t max_size_body_;
		
		std::vector<int> listen_;
		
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
		const std::vector<int> &getListen() const;
		const std::map<int, std::string> &getErrorPage() const;
		const std::vector<std::string> &getIndexFiles() const;

//-----------------------------------------------------------------------------

		void	setRoot(std::string const &root);
		void	setMaxSizeBody(std::string const max_size_body);
		void	addLocation(LocationConfig const &location);
		void	addListen(std::string const &port);


		
		void 	addErrorPage(const std::string &code, const std::string &path);

		void	addIndexFiles(std::string const &index_file);
		// const LocationConfig *findLocation(std::string const &uri) const;
		
		void	validateServer() const;

		void	print() const;
};
