/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 00:20:19 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/25 14:54:58 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

int	main(int ac, char *av[], char *envp[]) {

	(void)ac;
	(void)av;
	try {
		Config	config;
		Server	server(config, envp);

		std::map<int, std::vector<ServerConfig *> >	serverPortIsConfig = server.getPortIsConfig();
		std::map<int, int>							serverSocketIsPort = server.getSocketIsPort();

		for (std::map<int, std::vector<ServerConfig *> >::iterator it = serverPortIsConfig.begin(); it != serverPortIsConfig.end(); ++it) {
			std::cout << "Port : " << it->first << " has " << it->second.size() << " config" << std::endl;
		}

		for (std::map<int, int>::iterator it = serverSocketIsPort.begin(); it != serverSocketIsPort.end(); ++it) {
			std::cout << "Socked fd : " << it->first << " handles port : " << it->second << std::endl;
		}

		server.run();

	} catch (std::exception &e) {
		std::cout << e.what() << std::endl;
		return (1);
	}
	return (0);
}
