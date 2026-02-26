/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   LocationConfig.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 11:20:15 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/17 12:52:32 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOCATIONCONFIG_HPP
# define LOCATIONCONFIG_HPP

# include <map>
# include <string>
# include <vector>
# include <algorithm>
# include <fstream>
# include <iostream>
# include <sstream>
# include <vector>


class LocationConfig 
{
	private:
	
		std::string path_;
		std::string root_;
		std::string redirect_path_;
		std::string upload_path_;
		
		bool auto_index_;
		bool redirect_enabled_;
		bool upload_enabled_;
		
		int redirect_code_;
		size_t max_size_body_;
		
		std::vector<std::string> methods_;
		std::vector<std::string> index_files_;

		std::map<std::string, std::string> CGI_; 

	public:

		LocationConfig();
		LocationConfig(LocationConfig const &other);
		LocationConfig &operator=(LocationConfig const &other);
		~LocationConfig();

//----------------------------------------------------------------------------

		const std::string &getPath() const;
		const std::string &getRoot() const;
		const std::string &getRedirectPath() const;
		const std::string &getUploadPath() const;
		
		bool	isAutoIndexEnabled() const;
		bool	isRedirectEnabled() const;
		bool	isUploadEnabled() const;

		int		getRedirectCode() const;
		size_t 	getMaxSizeBody() const;
		
		const	std::vector<std::string> &getMethods() const;
		const	std::vector<std::string> &getIndexFiles() const;
		const	std::map<std::string,std::string> &getCgi() const;

//----------------------------------------------------------------------------

		void	setPath(std::string const &path);
		void	setRoot(std::string const &root);
		void	setRedirectPath(std::string const &redirect_target);
		void	setUploadPath(std::string const &redirect_path);

		void 	setAutoIndex(bool value);
		void	setRedirectEnabled(bool value);
		void	setUploadEnabled(bool value);

		void	setRedirectCode(std::string const &code);
		void	setMaxSizeBody(std::string const max_size_body);

		void	addMethods(std::string const &method);
		void	addIndexFiles(std::string const &index_file);
		void	addCGI(std::string const &extension, std::string const &path);

		void	print() const;

};

#endif
