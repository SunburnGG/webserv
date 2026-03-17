/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 21:18:24 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/17 15:55:03 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RESPONSE_HPP
# define RESPONSE_HPP

# include "../request/Request.hpp"
# include "../Parsing/ConfigResolver.hpp"
# include "../errors/Errors.hpp"
# include <vector>
# include <unistd.h>
# include <fcntl.h>
# include <sys/syscall.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <dirent.h>
# include <fstream>

class Request;

class Response {

	public:
		Response(Request &request, ResolvedConfig &config);
		~Response();

		std::string	static	readFile(std::string path);
		std::string	static	buildResponse(std::string version, int statusCode, std::string contentType, std::string body);
		std::string	static	findResource(std::string &uri);
		std::string	static	getStatusMsg(int &statusCode);
		std::string	const 	&getResponse(void) const	{ return (this->response_); };
		bool static	unknownMethod(std::string const &method);
		bool static allowedMethod(std::string const &method, std::vector<std::string> &configMethod);
		
	private:
		std::string	getContentType(std::string path);
		std::string	buildResponse(std::string version, int statusCode, std::string redirectPath);
		void		handleDefault(std::string &version, std::string &uri, ResolvedConfig &config);
		std::string	autoIndex(std::string &path, DIR *dir, ResolvedConfig &config);

		std::string	response_;
		
};

#endif
