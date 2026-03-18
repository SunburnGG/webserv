/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 14:10:49 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/18 12:30:14 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

volatile sig_atomic_t g_running = 1;

void handleSignal(int signum)
{
    (void)signum;
    g_running = 0;
}

int	main(int ac, char *av[]) {

	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = SIG_IGN;
	sigaction(SIGPIPE, &sa, NULL);

	struct sigaction sa_int;
	memset(&sa_int, 0, sizeof(sa_int));
	sa_int.sa_handler = handleSignal;
	sigaction(SIGINT, &sa_int, NULL);
	sigaction(SIGTERM, &sa_int, NULL);
	
	if (ac != 2) {
		std::cout << "Usage: ./webserv <config>" << std::endl;
		return (1);
	}
	
	try {
		ConfigParser	config(av[1]);
		if (DEBUG)
			config.printServers();
		Server			server(config);
		
		server.run();

	} catch (std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	return (0);
}
