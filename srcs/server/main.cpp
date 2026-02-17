/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 00:20:19 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 00:45:07 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

int	main(void) {

	Config1	config;
	Server1	server(config);

	std::map<int, std::vector<ServerConfig *>>	serverPortIsConfig = server.getPortIsConfig();
	std::map<int, int>							serverSocketIsPort = server.getSocketIsPort();

	for (std::map<int, std::vector<ServerConfig *>>::iterator it = serverPortIsConfig.begin(); it != serverPortIsConfig.end(); ++it) {
		std::cout << "Port : " << it->first << " has " << it->second.size() << " config" << std::endl;
	}

	for (std::map<int, int>::iterator it = serverSocketIsPort.begin(); it != serverSocketIsPort.end(); ++it) {
		std::cout << "Socked fd : " << it->first << " handles port : " << it->second << std::endl;
	}

	return (0);
}
