/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 22:07:52 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/27 13:40:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Response.hpp"

Response::Response(Request &request, ResolvedConfig &config) {
	
	ConfigResolver::print(config);
	struct stat stats;

	std::string	version = request.getVersion();

	// Not Allowed Method
	if (!allowedMethod(request.getMethod(), config.methods_)) {
		// Check if there is an error custom page and if it exists, else give default error page
		if (config.error_page_.count(405) && stat(config.error_page_[405].c_str(), &stats) != -1)
			this->response_ = buildResponse(version, 405, "text/html", readFile(config.error_page_[405]));
		else
			this->response_ = buildResponse(version, 405, "text/html", readFile("./www/errors/405_default.html"));
		return ;
	}

	// Default page
	std::string uri = request.getUri();
	if (uri == "/") {
		handleDefault(version, config);
		return ;
	}

	// Redirection
	if (config.redirect_enabled_) {
		this->response_ = buildResponse(version, 301, config.redirect_path_);
		return ;
	}

	std::string	path = config.root_ + uri;
	// Not Found
	if (stat(path.c_str(), &stats) == -1) {
		// Check if there is an error custom page and if it exists, else give default error page
		if (config.error_page_.count(404) && stat(config.error_page_[404].c_str(), &stats) != -1)
			this->response_ = buildResponse(version, 404, "text/html", readFile(config.error_page_[404]));
		else	
			this->response_ = buildResponse(version, 404, "text/html", readFile("./www/errors/404_default.html"));
		return ;
	}
	
	// Exists but cannot read
	if (access(path.c_str(), R_OK) == -1) {
		// Check if there is an error custom page and if it exists, else give default error page
		if (config.error_page_.count(403) && stat(config.error_page_[403].c_str(), &stats) != -1)
			this->response_ = buildResponse(version, 403, "text/html", readFile(config.error_page_[403]));
		else
			this->response_ = buildResponse(version, 403, "text/html", readFile("./www/errors/403_default.html"));
		return ;
	}

	// Server error
	std::string body = readFile(path);
	if (body.empty()) {
		// Check if there is an error custom page and if it exists, else give default error page
		if (config.error_page_.count(500) && stat(config.error_page_[500].c_str(), &stats) != -1)
			this->response_ = buildResponse(version, 500, "text/html", readFile(config.error_page_[500]));
		else
			this->response_ = buildResponse(version, 500, "text/html", readFile("./www/errors/500_default.html"));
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
		case 201:
			return ("Created");
		case 301:
			return ("Moved Permanently");
		case 400:
			return ("Bad Request");
		case 413:
			return ("Content Too Large");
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

std::string	Response::buildResponse(std::string version, int statusCode, std::string redirectPath) {

	std::stringstream	response;

	response << version << " ";
	response << statusCode << " ";
	response << getStatusMsg(statusCode) << "\r\n";
	response << "Location: " << redirectPath << "\r\n\r\n";

	return (response.str());	
}

void	Response::handleDefault(std::string &version, ResolvedConfig &config) {

	std::string					root = config.root_;
	std::vector<std::string>	index = config.index_files_;
	struct stat					stats;

	// Looking through given indexes
	std::string	customIndex;
	if (!index.empty()) {
		for (std::vector<std::string>::iterator it = index.begin(); it != index.end(); ++it) {
			customIndex = root + *it;
			if (stat(customIndex.c_str(), &stats) != -1 && access(customIndex.c_str(), R_OK) != -1) {
				this->response_ = buildResponse(version, 200, "text/html", readFile(customIndex));
				return ;	
			}
		}
	}

	// Default page
	std::string defaultIndex = "./www/index/index.html";

	// Default page Not Found
	std::map<int, std::string>	error = config.error_page_;
	if (stat(defaultIndex.c_str(), &stats) == -1) {
		if (error.count(404) && stat(error[404].c_str(), &stats) != -1 && access(error[404].c_str(), R_OK) != -1)
			this->response_ = buildResponse(version, 404, "text/html", readFile(config.error_page_[404]));
		else	
			this->response_ = buildResponse(version, 404, "text/html", readFile("./www/errors/404_default.html"));
		return ;
	}

	// Default page not readable
	if (access(defaultIndex.c_str(), R_OK) == -1) {
		if (error.count(403) && stat(error[403].c_str(), &stats) != -1 && access(error[403].c_str(), R_OK) != -1)
			this->response_ = buildResponse(version, 403, "text/html", readFile(config.error_page_[403]));
		else	
			this->response_ = buildResponse(version, 403, "text/html", readFile("./www/errors/403_default.html"));
		return ;
	}

	this->response_ = buildResponse(version, 200, "text/html", readFile(defaultIndex));
	return ;
}
