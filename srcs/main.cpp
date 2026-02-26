/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 14:10:49 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 14:31:24 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

int	main(int ac, char *av[], char *envp[]) {

	if (ac != 2) {
		std::cout << "Usage: ./webserv <config>" << std::endl;
		return (1);
	}
	
	try {
		ConfigParser	config(av[1]);
		Server			server(config.getServer(), envp);

		server.run();

	} catch (std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	return (0);
}
