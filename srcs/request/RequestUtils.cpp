/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestUtils.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:45:54 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 16:05:26 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"

std::string	getMethod(std::string &request) {

	std::string	method = "";
	
	for (std::string::iterator it = request.begin(); *it != ' '; ++it) {
		method.push_back(*it);
	}
	if (method != "GET" && method != "POST" && method != "DELETE")
		throw Request::UnknownMethodException();
	return (method);
}

std::string	getPath(std::string &request) {
	
	std::string				path = "";
	std::string::iterator	it = request.begin();

	while (*it != '/') {
		++it;
	}
	while (*it != ' ') {
		path.push_back(*it);
		++it;
	}
	return (path);
}

std::string	getVersion(std::string &request) {
	
	std::string				version = "";
	std::string::iterator	it = request.begin();

	while (*it != '/') {
		++it;
	}
	while (*it != ' ') {
		++it;
	}
	++it;
	while (*it != '\n') {
		version.push_back(*it);
		++it;
	}
	return (version);
}

std::string	getClientData(std::string &request) {
	
	std::string				clientData = "";
	std::string::iterator	it = request.begin();

	while (*it != '\n') {
		++it;
	}
	++it;
	while (it != request.end()) {
		clientData.push_back(*it);
		++it;
	}
	return (clientData);
}

// [TRACE] 2026-02-16 15:17:33 : GET / HTTP/1.1
// [TRACE] 2026-02-16 15:17:33 : GET /style.css HTTP/1.1
// [TRACE] 2026-02-16 15:17:33 : GET /42-logo.png HTTP/1.1
// [TRACE] 2026-02-16 15:17:36 : GET /POST.html HTTP/1.1
// [TRACE] 2026-02-16 15:17:36 : GET /confetti.js HTTP/1.1
// [TRACE] 2026-02-16 15:17:42 : GET /GET.html HTTP/1.1
// [TRACE] 2026-02-16 15:17:44 : GET /delete.html HTTP/1.1
// [TRACE] 2026-02-16 15:17:48 : GET /download HTTP/1.1
// [TRACE] 2026-02-16 15:17:48 : GET /download/ HTTP/1.1
// [TRACE] 2026-02-16 15:17:51 : GET /cgi-bin/uploads/42.j