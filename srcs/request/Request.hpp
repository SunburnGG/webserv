/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:33:55 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 16:05:59 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REQUEST_HPP
# define REQUEST_HPP

# include <string>
# include <iostream>
# include <exception>
# include <fcntl.h>
# include "RequestUtils.hpp"

class	Request {

	public:
		Request(std::string	&request);
		Request(Request const &other);
		Request	&operator=(Request const &other);
		~Request();

		void	display() const;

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
		
	private:
		Request();

		std::string	method_;
		std::string	path_;
		std::string	version_;
		std::string	clientData_;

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