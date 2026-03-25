/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 22:07:52 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/25 12:59:26 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Response.hpp"

Response::Response(Request &request, ResolvedConfig &config) {

	struct stat stats;
	std::string	version = request.getVersion();

	if (DEBUG)
		request.display();
		
	// Unknown Method
	if (unknownMethod(request.getMethod())) {
		this->response_ = sendError(403, config, version);
		return ;
	}

	// Not Allowed Method
	if (!allowedMethod(request.getMethod(), config.methods_)) {
		this->response_ = sendError(405, config, version);
		return ;
	}

	// Body is too big
	if (config.max_size_body_ < request.getBody().size()) {
		this->response_ = sendError(413, config, version);
		return ;
	}
	
	// Default page
	std::string	uri = request.getUri();
	size_t pos = uri.find_last_of('/');
	if (pos == uri.size() - 1) {
		handleDefault(version, uri, config);
		return ;
	}

	// Redirection
	if (config.redirect_enabled_) {
		this->response_ = buildResponse(version, config.redirect_code_, config.redirect_path_);
		return ;
	}

	// Auto Index
	if (config.auto_index_) {
		std::string newPath = config.root_ ;
		DIR *dir = opendir(newPath.c_str());
		if (!dir) {
			this->response_ = sendError(404, config, version);
			return ;
		}
		this->response_ = buildResponse(version, 200, "text/html", autoIndex(newPath, dir, config));
		closedir(dir);
		return ;
	}

	if (request.getMethod() == "POST") {
	
		std::string	path 		= config.root_ + uri;
		size_t		pos 		= path.find_last_of("/");
		std::string realPath	= path.substr(0, pos);

		struct stat st;
		int status = 200;
		std::string html = "<h1>OK<h1/>";
		// Create directory if doesnt exist
		if (stat(realPath.c_str(), &st) == -1) {
			if (mkdir(realPath.c_str(), 0755) != 0) {
				this->response_ = sendError(500, config, version);
				return;
			}
			status = 201;
			html = "<h1>Created<h1/>";
		}
		
		if (stat(path.c_str(), &st) == -1)
			status = 201;
	
		// Write in file the body
		std::ofstream file(path.c_str());
		if (!file.is_open()) {
			this->response_ = sendError(500, config, version);
			return;
		}
		file << request.getBody();
		file.close();

		this->response_ = buildResponse(version, status, "text/html", html);
		return;	
	}

	if (request.getMethod() == "DELETE") {

		struct stat st;
		std::string realPath = config.root_ + uri;
		// Check if file exists
		if (stat(realPath.c_str(), &st) == -1) {
			this->response_ = sendError(404, config, version);
			return;
		}

		// Check if it's a file
		if (S_ISDIR(st.st_mode)) {
			this->response_ = sendError(403, config, version);
			return;
		}

		// Delete the file
		if (remove(realPath.c_str()) != 0) {
			this->response_ = sendError(500, config, version);
			return;
		}

		this->response_ = buildResponse(version, 204, "text/plain", "");
		return;
	}

	if (request.getMethod() == "GET") {

		std::string resourcePath;
		std::string locationPath = request.getLocationPath();
		std::string	resource = findResource(uri);
		
		// // Check index
		std::string				 customIndex;
		std::vector<std::string> index = config.index_files_;
		if (!index.empty() && resource == config.path_) {
			for (std::vector<std::string>::iterator it = index.begin(); it != index.end(); ++it) {
				customIndex = config.root_ + "/" + *it;
				bool indexExist = false;
				bool indexAccess = false;
				if (stat(customIndex.c_str(), &stats) == -1) {
					this->response_ = sendError(404, config, version);
					continue ;
				}
				indexExist = true;
				if (access(customIndex.c_str(), R_OK) == -1) {
					this->response_ = sendError(403, config, version);
					continue ;
				}
				indexAccess = true;
				if (indexExist && indexAccess) {
					this->response_ = buildResponse(version, 200, getContentType(customIndex), readFile(customIndex));
					return ;
				}
			}
			return ;
		}

		if (config.root_.find(locationPath) == std::string::npos && stat((config.root_ + locationPath + resource).c_str(), &stats) != -1) {
			resourcePath = config.root_ + locationPath + resource;
		}
		else
			resourcePath = config.root_ + resource;
		// Not Found
		if (stat(resourcePath.c_str(), &stats) == -1) {
			this->response_ = sendError(404, config, version);
			return ;
		}
		
		// Exists but cannot read
		if (access(resourcePath.c_str(), R_OK) == -1) {
			this->response_ = sendError(403, config, version);
			return ;
		}

		// Server error
		std::string body = readFile(resourcePath);
		if (body.empty()) {
			this->response_ = sendError(500, config, version);
			return ;
		}

		std::string	contentType = getContentType(resourcePath);
		this->response_ = buildResponse(version, 200, contentType, body);
	}
}

Response::~Response() {
}

bool	Response::unknownMethod(std::string const &method) {
	
	if (method != "GET" && method != "POST" && method != "DELETE")
		return (true);
	return (false);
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
	if (path.find(".gif") != std::string::npos)
		return ("image/gif");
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
		case 204:
			return ("No Content");
		case 301:
			return ("Moved Permanently");
		case 302:
			return ("Found");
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
		case 504:
			return ("Gateway Timeout");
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

void	Response::handleDefault(std::string &version, std::string &uri, ResolvedConfig &config) {

	std::string					root = config.root_;
	std::vector<std::string>	index = config.index_files_;
	struct stat					stats;

	// Looking through given indexes
	std::string	customIndex;
	if (!index.empty()) {
		for (std::vector<std::string>::iterator it = index.begin(); it != index.end(); ++it) {
			customIndex = config.root_ + "/" + *it;
			bool indexExist = false;
			bool indexAccess = false;
			if (stat(customIndex.c_str(), &stats) == -1) {
				this->response_ = sendError(404, config, version);
				continue ;
			}
			indexExist = true;
			if (access(customIndex.c_str(), R_OK) == -1) {
				this->response_ = sendError(403, config, version);
				continue ;
			}
			indexAccess = true;
			if (indexExist && indexAccess) {
				this->response_ = buildResponse(version, 200, getContentType(customIndex), readFile(customIndex));
				return ;
			}
		}
		return ;
	}

	// Directories
	if (config.path_.empty()) {
		uri = "." + uri;
		DIR *dir = opendir((uri).c_str());
		if (!dir) {
			this->response_ = sendError(404, config, version);
			return ;
		}
		this->response_ = buildResponse(version, 200, "text/html", autoIndex(uri, dir, config));
		closedir(dir);
	}
	else
		this->response_ = sendError(404, config, version);
	return ;
}

std::string	Response::autoIndex(std::string &path, DIR *dir, ResolvedConfig &config) {

	std::string					autoIndex;
	struct dirent				*entry;
    std::vector<std::string>	dirs;
    std::vector<std::string>	files;

	// Read directory
    while ((entry = readdir(dir)) != NULL) {
		struct stat st;
        std::string name = entry->d_name;

		// Skip "."
        if (name == ".")
            continue;

        std::string fullPath = path + "/" + name;
        if (stat(fullPath.c_str(), &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode))
            dirs.push_back(name);
        else
            files.push_back(name);
    }

    // Sort
    std::sort(dirs.begin(), dirs.end());
    std::sort(files.begin(), files.end());

	// Create HTML page
    autoIndex = "<html><head><title>Index of " + path + "</title></head>";
    autoIndex += "<body>";
    autoIndex += "<h1>Index of " + path + "</h1>";
    autoIndex += "<ul>";
	
    // Add ".." if not root
    if (path == "./www/list/" || path == "./www/list")
        autoIndex += "<li><a href=\"/\">..</a></li>";
	else
		autoIndex += "<li><a href=\"..\">..</a></li>";

    // Handle directories
    for (size_t i = 1; i < dirs.size(); ++i) {
        std::string name = dirs[i];
		if (config.auto_index_)
        	autoIndex += "<li><a href=\"" + path + "/" + name + "/\">" + name + "/</a></li>";
		else
			autoIndex += "<li><a href=\"" + name + "/\">" + name + "/</a></li>";
    }

    // Handle files
    for (size_t i = 0; i < files.size(); ++i)
        autoIndex += "<li>" + files[i] + "</li>";

    autoIndex += "</ul></body></html>";
    return (autoIndex);
}

std::string	Response::findResource(std::string &uri) {

	std::string	resource;

	size_t pos = uri.find_last_of("/");
	if (pos == std::string::npos)
		return (uri);
	resource = uri.substr(pos);
	return (resource);
}
