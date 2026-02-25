/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 21:18:24 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/25 01:17:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RESPONSE_HPP
# define RESPONSE_HPP

# include "../request/Request.hpp"
# include <unistd.h>
# include <fcntl.h>
# include <sys/syscall.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fstream>

class Response {

	public:
		Response(Request &request);
		~Response();

		std::string	const &getResponse(void) const	{ return (this->response_); };

	private:
		bool		allowedMethod(std::string const &method);
		std::string	getContentType(std::string path);
		std::string	readFile(std::string path);
		std::string	getStatusMsg(int &statusCode);
		std::string	buildResponse(std::string version, int statusCode, std::string contentType, std::string body);

		std::string	response_;
		
};

#endif
