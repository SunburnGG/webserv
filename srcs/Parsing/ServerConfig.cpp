/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:23:32 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/18 15:42:55 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerConfig.hpp"

ServerConfig::ServerConfig()
{
    
}

ServerConfig::~ServerConfig()
{
    
}

void    ServerConfig::addListen(std::string const &port)
{
    std::istringstream iss(port);
    int n;
    
    if (!iss >> n)
        throw std::runtime_error("Invalid listen value");
    listen_.push_back(n);
}