/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:26:09 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/03 17:18:19 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"

Request::Request() : method_(), uri_(), query_(), version_(), header_(), body_(), cgi_() {
}

Request::Request(std::string &request) {

	if (request.empty())
		throw Request::IsEmptyException();

	this->method_	= findMethod(request);
	this->uri_		= findUri(request);
	this->query_	= findQuery(request);
	this->version_	= findVersion(request);
	this->header_	= findHeader(request);
	this->body_		= findBody(request);
	this->cgi_		= findCGI(request);
}

Request::~Request() {
}

Request::Request(Request const &other) {
	
	if (this != &other) {
		*this = other;
	}
}

Request	&Request::operator=(Request const &other) {

	if (this != &other) {
		this->method_ = other.method_;
		this->uri_ = other.uri_;
		this->query_ = other.query_;
		this->version_ = other.version_;
		this->header_ = other.header_;
		this->body_ = other.body_;
		this->cgi_ = other.cgi_;
	}
	return (*this);
}

void	Request::display() {

	std::cout << "Method : " << this->method_ << std::endl;
	std::cout << "Uri : " << this->uri_ << std::endl;
	std::cout << "Query : " << this->query_ << std::endl;
	std::cout << "Version : " << this->version_ << std::endl;
	std::cout << "Header : ";
	for (std::map<std::string, std::string>::iterator it = this->header_.begin(); it != this->header_.end(); ++it) {
		std::cout << it->first << ": " << it->second << std::endl;
	}
	std::cout << "Body : " << this->body_ << std::endl;
	std::cout << "CGI : " << this->cgi_ << std::endl;
}

std::string	Request::findMethod(std::string &request) {
	
	std::string	method;

	size_t end = request.find(' ');
	if (end == std::string::npos)
		throw InvalidRequest();

	method = request.substr(0, end);
	// if (method != "GET" && method != "POST" && method != "DELETE")
	// 	throw UnknownMethodException();
	return (method);
}

std::string Request::findFullUri(std::string &request) {

	std::string	requestLine;
	std::string fullUri;

	size_t lineEnd = request.find("\r\n");
	if (lineEnd == std::string::npos)
		throw InvalidRequest();
	requestLine = request.substr(0, lineEnd);

	size_t start = requestLine.find(" ");
	if (start == std::string::npos)
		throw InvalidRequest();
	
	size_t end = requestLine.find(" ", start + 1);
	if (end == std::string::npos)
		throw InvalidRequest();

	fullUri = requestLine.substr(start + 1, end - start - 1);
	return (fullUri);
}

std::string	Request::findUri(std::string &request) {

	std::string fullUri = findFullUri(request);
	std::string	uri;

	size_t pos = fullUri.find("?");
	if (pos == std::string::npos)
		return (fullUri);

	uri = fullUri.substr(0, pos);
	return (uri);
}

std::string Request::findQuery(std::string &request) {
	
	std::string fullUri = findFullUri(request);
	std::string	query;

	size_t pos = fullUri.find("?");
	if (pos == std::string::npos)
		return ("");

	query = fullUri.substr(pos + 1);
	return (query);
}

std::string	Request::findVersion(std::string &request) {

	std::string	version;
	
	size_t start = request.find(' ');
	if (start == std::string::npos)
		throw InvalidRequest();

	size_t mid = request.find(' ', start + 1);
	if (mid == std::string::npos)
		throw InvalidRequest();

	size_t end = request.find("\r\n", mid + 1);
	if (end == std::string::npos)
		throw InvalidRequest();

	version = request.substr(mid + 1, end - mid - 1);
	return (version);
}

std::map<std::string, std::string>	Request::findHeader(std::string &request) {

	std::map<std::string, std::string>	header;

	size_t start = request.find("\r\n");
	if (start == std::string::npos)
		throw InvalidRequest();

	size_t end = request.find("\r\n\r\n");
	if (end == std::string::npos)
		throw InvalidRequest();
	
	std::string			headerRaw = request.substr(start + 2, end - start - 2);
	std::istringstream	headerStream(headerRaw);
	std::string			headerLine;

	// Looping through each line
	while (std::getline(headerStream, headerLine)) {
		// Remove '\r' at the end
		if (!headerLine.empty() && headerLine[headerLine.size() - 1] == '\r')
			// Only remove 1 at the back because getline removes '\n'
			headerLine.erase(headerLine.size() - 1);
		
		size_t pos = headerLine.find(':');
		if (pos != std::string::npos) {
			std::string key = headerLine.substr(0, pos);
			std::string value = headerLine.substr(pos + 2);
			header[key] = value;
		}
	}
	return (header);
}

std::string	Request::findBody(std::string &request) {

	std::string	body;

	size_t pos = request.find("\r\n\r\n");
	if (pos == std::string::npos)
		throw InvalidRequest();
	
	body = request.substr(pos + 4);
	return (body);
}

bool	Request::findCGI(std::string &request) {
	
	size_t	pos = request.find(".py");
	if (pos != std::string::npos)
		return (true);
	return (false);
}
