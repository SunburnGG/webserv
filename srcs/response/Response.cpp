/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 22:07:52 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 16:03:36 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Response.hpp"

Response::Response(Request &request, ResolvedConfig &config) {
	
	
	std::string	version = request.getVersion();
	// Not Allowed Method
	if (!allowedMethod(request.getMethod(), config.methods_)) {
		this->response_ = buildResponse(version, 405, "text/html", readFile("./www/index/error_405.html"));
		return ;
	}

	std::string uri = request.getUri();
	if (uri == "/") {
		std::string path1 = config.root_ + config.index_files_[0];
		this->response_ = buildResponse(version, 200, "text/html", readFile(path1));
		return ;
	}
	std::string	path = config.root_ + request.getUri();
	struct stat stats;
	// Not Found
	if (stat(path.c_str(), &stats) == -1) {
		this->response_ = buildResponse(version, 404, "text/html", readFile("./www/index/error_404.html"));
		return ;
	}
	
	// Exists but cannot read
	if (access(path.c_str(), R_OK) == -1) {
		this->response_ = buildResponse(version, 403, "text/html", readFile("./www/index/error_403.html"));
		return ;
	}

	// Server error
	std::string body = readFile(path);
	if (body.empty()) {
		this->response_ = buildResponse(version, 500, "text/html", readFile("./www/index/error_500.html"));
		return ;
	}

	std::string	contentType = getContentType(path);
	this->response_ = buildResponse(version, 200, contentType, body);
}

Response::~Response() {
}

bool	Response::allowedMethod(std::string const &method, std::vector<std::string> &configMethod) {

	for (std::vector<std::string>::iterator it = configMethod.begin(); it != configMethod.end(); ++it) {
		if (method == *it)
			return (true);
	}
	return (false);
}

std::string	Response::getContentType(std::string path) {
	
	if (path.find(".html") != std::string::npos)
		return ("text/html");
	if (path.find(".css") != std::string::npos)
		return ("text/css");
	if (path.find(".png") != std::string::npos)
		return ("image/png");
	return ("text/html");
}

std::string	Response::readFile(std::string path) {

	std::ifstream	file(path.c_str());
	if (!file.is_open()) {
		std::cout << "Cannot open file : " << path << std::endl;
		return ("");
	}
	
	std::stringstream	body;
	body << file.rdbuf();
	return (body.str());
}

std::string	Response::getStatusMsg(int &statusCode) {
	
	switch (statusCode) {
		case 200:
			return ("OK");
		case 403:
			return ("Forbidden");
		case 404:
			return ("Not Found");
		case 405:
			return ("Method Not Allowed");
		case 500:
			return ("Internal Server Error");
		default:
			return ("Error");
	}
}

std::string	Response::buildResponse(std::string version, int statusCode, std::string contentType, std::string body) {

	std::stringstream	response;

	response << version << " ";
	response << statusCode << " ";
	response << getStatusMsg(statusCode) << "\r\n";
	response << "Content-Type: " << contentType << "\r\n";
	response << "Content-Length: " << body.size() << "\r\n\r\n";
	response << body;

	return (response.str());
}
