/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Config.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 00:13:49 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 00:36:53 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Config1::Config1() {
	
	std::vector<int>	listen1;
	std::vector<int>	listen2;
	listen1.push_back(1234);
	listen2.push_back(4321);
	listen2.push_back(1234);

	ServerConfig		config1(listen1);
	ServerConfig		config2(listen2);
	this->serverConfig_.push_back(config1);
	this->serverConfig_.push_back(config2);
}

Config1::~Config1() {
}
