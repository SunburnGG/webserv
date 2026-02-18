/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Location.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 11:20:15 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/17 12:52:32 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <map>
#include <string>
#include <vector>

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>


class Location 
{
	private:
	
		std::string path_;
		std::string root_;
		std::string redirect_target_;
		std::string upload_path_;
		
		bool autoindex_;
		bool redirect_enabled_;
		bool upload_enabled_;
		
		int redirect_code_;
		
		std::vector<std::string> methods_;
		std::vector<std::string> index_files_;

		std::map<std::string, std::string> cgi_; 

	public:

		Location();
		Location(Location const &other);
		Location &operator=(Location const &other);
		~Location();

		const std::string &getPath() const;
		const std::string &getRoot() const;
		const std::string &getRedirectTarget() const;
		const std::string &getUploadPath() const;
		
		bool isAutoindexEnabled() const;
		bool hasRedirect() const;
		bool isUploadEnabled() const;

		int getRedirectCode() const;
		
		const std::vector<std::string> &getMethods() const;
		const std::vector<std::string> &getIndexFiles() const;
		const std::map<std::string,std::string> &getCgi() const;
};


// class Location
// {
// 	public:
// 		Location();
// 		Location(Location const &other);
// 		Location	&operator=(Location const &other);
// 		~Location();

// 	private:
// 		std::map<std::string, std::string>	locations_;
// };