/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Config.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 00:13:49 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/18 11:41:17 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

Config::Config() {
	
	std::vector<int>	listen1;
	std::vector<int>	listen2;
	std::vector<int>	listen3;
	listen1.push_back(1234);
	listen2.push_back(1234);
	listen2.push_back(4321);
	listen3.push_back(2142);

	ServerConfig		config1(listen1);
	ServerConfig		config2(listen2);
	ServerConfig		config3(listen3);
	this->serverConfig_.push_back(config1);
	this->serverConfig_.push_back(config2);
	this->serverConfig_.push_back(config3);
}

Config::Config(std::string &path) {
	(void)path;
}

Config::~Config() {
}
