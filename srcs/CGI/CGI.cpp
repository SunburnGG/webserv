/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGI.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 14:03:50 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 13:50:32 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CGI.hpp"

int	CGI::doCGI(Client *client, char **envp) {

	Request	request = client->getRequestParsed();
	std::string	fullPath = "../../www" + request.getUri();
	struct stat	stats;

	// Not Found
	if (stat(fullPath.c_str(), &stats) == -1)
		return (404);

	// Exists but cannot exec
	if (access(fullPath.c_str(), X_OK) == -1)
		return (403);
	
	std::string	script = Response::readFile(fullPath);
	if (script.empty())
		return (500);
	
	int	status;
	pid_t pid = fork();
	std::string str1 = "/usr/bin/python3";
	std::string str2 = "../../www/cgi-bin/test.py";
	char **argv = new char*[3];
	argv[0] = new char[str1.size() + 1];
	strcpy(argv[0], str1.c_str());
	argv[1] = new char[str2.size() + 1];
	strcpy(argv[1], str2.c_str());
	argv[2] = NULL;

	if (pid == -1)
		throw ForkFailure();
	if (pid == 0) {
		dup2(client->getFd(), STDIN_FILENO);
		std::cout << request.getBody() << std::endl;
		dup2(client->getFd(), STDOUT_FILENO);
		execve(argv[0], argv, envp);
		throw ExecveFailure();
	}
	waitpid(pid, &status, 0);
	return (200);
}
