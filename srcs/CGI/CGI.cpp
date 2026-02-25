/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGI.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 14:03:50 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/25 15:14:10 by dkittaya         ###   ########.fr       */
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
	
	pid_t pid = fork();
	char **arg;
	if (pid == -1)
		throw ForkFailure();
	if (pid == 0) {
		execve(fullPath.c_str(), arg, envp);
		throw ExecveFailure();
	}
	waitpid(pid, 0, 0);
	return (200);
}
