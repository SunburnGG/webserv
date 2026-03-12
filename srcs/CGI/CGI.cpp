/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGI.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 14:03:50 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/12 14:10:01 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CGI.hpp"

std::string CGI::doCGI(Client *client, ResolvedConfig &config)
{
    Request		request	 = client->getRequestParsed();
    std::string version	 = request.getVersion();
    std::string uri      = request.getUri();
    std::string resource = Response::findResource(uri);
    std::string fullPath = config.root_ + resource;

    char        **envp	 = buildEnv(request);
    std::string cgi      = request.getCGI();

    std::string path = config.CGI_[cgi].substr(1, config.CGI_[cgi].size() - 1);
    
    // Check if body size it too big
    if (request.getMethod() == "POST" && config.max_size_body_ < request.getBody().size()) {
        CGI::deleteEnv(envp);
		return (sendError(413, config, version));
    }
    struct stat stats;
    // Check if exec bin exists
    if (stat(path.c_str(), &stats) == -1) {
        CGI::deleteEnv(envp);
        return (sendError(404, config, version));
    }   
	// Check if script exists
    if (stat(fullPath.c_str(), &stats) == -1) {
        CGI::deleteEnv(envp);
        return (sendError(404, config, version));
    }
	// Check if script can exec
    if (access(fullPath.c_str(), X_OK) == -1) {
        CGI::deleteEnv(envp);
        return (sendError(403, config, version));
    }

    // Creating pipes to receive response from child
    int parentFd[2], childFd[2];
    if (pipe(parentFd) == -1 || pipe(childFd) == -1) {
        CGI::deleteEnv(envp);
        return (sendError(500, config, version));
    }

    pid_t pid = fork();
    if (pid == -1) {
        CGI::deleteEnv(envp);
        return (sendError(500, config, version));
    }
    if (pid == 0) {
        // Replacing STDIN by parent read fd and STDOUT by child write fd
        dup2(parentFd[0], STDIN_FILENO);
        dup2(childFd[1], STDOUT_FILENO);

		close(parentFd[0]);
        close(parentFd[1]);
        close(childFd[0]);
        close(childFd[1]);

        char *argv[3];
        argv[0] = new char [path.size() + 1];
        argv[1] = new char [fullPath.size() + 1];
        argv[0] = strcpy(argv[0], path.c_str());
        argv[1] = strcpy(argv[1], fullPath.c_str());
        argv[2] = NULL;

        execve(argv[0], argv, envp);
        delete argv[1];
		delete argv[0];
        CGI::deleteEnv(envp);
    }
    std::string response;
    char		buffer[BUFFER_SIZE];
	std::string body = request.getBody();

    // Closing unused fds
    close(parentFd[0]);
    close(childFd[1]);

    // Send request body to child
    write(parentFd[1], body.c_str(), body.size());

    // Read child response
	int bytes_read = 1;
    while (bytes_read > 0) {
		bytes_read = read(childFd[0], buffer, BUFFER_SIZE);
        response.append(buffer, bytes_read);
	}
    waitpid(pid, NULL, 0);

    // Closing fds and delete
    close(parentFd[1]);
    close(childFd[0]);
	CGI::deleteEnv(envp);

	response = CGI::buildCGIResponse(version, 200, response);
    return (response);
}

std::vector<std::string>   CGI::createEnv(Request &request) {

    std::vector<std::string>            env;
    std::map<std::string, std::string>  headers = request.getHeader();

    env.push_back("REQUEST_METHOD=" + request.getMethod());
    env.push_back("SCRIPT_NAME=" + request.getUri());
    env.push_back("SERVER_PROTOCOL=" + request.getVersion());
    env.push_back("GATEWAY_INTERFACE=CGI/1.1");

    if (headers.count("Content-Length"))
        env.push_back("CONTENT_LENGTH=" + headers["Content-Length"]);

    if (headers.count("Content-Type"))
        env.push_back("CONTENT_TYPE=" + headers["Content-Type"]);

    if (!request.getQuery().empty())
        env.push_back("QUERY_STRING=" + request.getQuery());

    for (std::map<std::string, std::string>::iterator it = headers.begin(); it != headers.end(); ++it) {
        std::string key     = it->first, value = it->second;
        std::string envKey  = key;
    
        for (size_t i = 0; i < envKey.size(); ++i) {
            if (envKey[i] == '-')
                envKey[i] = '_';
            else
                envKey[i] = toupper(envKey[i]);
        }

        if (envKey != "CONTENT_LENGTH" && envKey != "CONTENT_TYPE")
            envKey = "HTTP_" + envKey;
        env.push_back(envKey + "=" + value);
    }
    return (env);
}

char    **CGI::convertEnv(std::vector<std::string> &vectEnv) {
    
	size_t	envSize = vectEnv.size();
    char	**envp = new char *[envSize + 1];

	for (size_t i = 0; i < envSize; ++i) {
        envp[i] = new char [vectEnv[i].size() + 1];
		strcpy(envp[i], vectEnv[i].c_str());
	}
	envp[envSize] = NULL;
	return (envp);
}

char    **CGI::buildEnv(Request &request) {

    std::vector<std::string>    vectEnv = createEnv(request);
	char		                **envp  = convertEnv(vectEnv);
    
    return (envp);
}

void    CGI::deleteEnv(char **envp) {
    
    int i = 0;
    while (envp[i] != NULL) {
        delete [] envp[i];
        ++i;
    }
    delete [] envp;
}

std::string	CGI::buildCGIResponse(std::string &version, int statusCode, std::string &body) {
	
	std::stringstream	response;

	response << version << " ";
	response << statusCode << " ";
    response << Response::getStatusMsg(statusCode) << "\r\n";
	response << body;

	return (response.str());
}

CGI::~CGI()
{
    return ;
}