/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:33:55 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/03 17:08:54 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REQUEST_HPP
# define REQUEST_HPP

# include <map>
# include <string>
# include <sstream>
# include <iostream>
# include <exception>
# include <fcntl.h>

class	Request {

	public:
		Request();
		Request(std::string	&request);
		Request(Request const &other);
		Request	&operator=(Request const &other);
		~Request();

		void	display();

		std::string const	&getMethod(void)	const { return (this->method_); };
		std::string const	&getUri(void)		const { return (this->uri_); };
		std::string const	&getQuery(void)		const { return (this->query_); };
		std::string const	&getVersion(void)	const { return (this->version_); };
		std::string const 	&getBody(void)		const { return (this->body_); };
		bool		const	&getCGI(void)		const { return (this->cgi_); };
		std::map<std::string, std::string> 		const &getHeader(void)	const { return (this->header_); };

		class	IsEmptyException : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Request: Empty request");
				}
		};

		class	UnknownMethodException : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Request: Unknown method");
				}
		};

		class	InvalidRequest : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: Request: Invalid request");
				}
		};		
		
	private:
		std::string	findMethod(std::string &request);
		std::string findFullUri(std::string &request);
		std::string	findUri(std::string &request);
		std::string findQuery(std::string &request);
		std::string	findVersion(std::string &request);
		std::map<std::string, std::string>	findHeader(std::string &request);
		std::string	findBody(std::string &request);
		bool		findCGI(std::string &request);

		std::string	method_;
		std::string	uri_;
		std::string query_;
		std::string	version_;
		std::map<std::string, std::string>	header_;
		std::string	body_;
		bool		cgi_;

};

#endif

// GET /GET.html HTTP/1.1
// Host: localhost:3434
// User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:140.0) Gecko/20100101 Firefox/140.0
// Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8
// Accept-Language: en-US,en;q=0.5
// Accept-Encoding: gzip, deflate, br, zstd
// Connection: keep-alive
// Referer: http://localhost:3434/
// Cookie: session_id=79e48658-dd63-45f9-b061-4a2442cab8c9
// Upgrade-Insecure-Requests: 1
// Sec-Fetch-Dest: document
// Sec-Fetch-Mode: navigate
// Sec-Fetch-Site: same-origin
// Sec-Fetch-User: ?1
// Priority: u=0, i