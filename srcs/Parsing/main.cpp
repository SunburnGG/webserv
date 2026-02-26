/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 12:41:57 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/26 14:21:50 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ConfigResolver.hpp"

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;

    try
    {
        ConfigParser config(argv[1]);
        // config.printServers();

        // const ServerConfig *server = config.findServer(8080);
        // const LocationConfig *location = server->findLocation("/images");
        // ResolvedConfig newconfig = ConfigResolver::resolve(*server, location);

        
        // ConfigResolver::print(newconfig);
        
        
    }
    catch (std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return (0);
}
     