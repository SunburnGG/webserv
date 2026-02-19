/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:23:32 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/19 16:30:30 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerConfig.hpp"

ServerConfig::ServerConfig()
{
    
}

ServerConfig::~ServerConfig()
{
    
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

const std::string &ServerConfig::getRoot() const
{
    return (this->root_);
}

size_t ServerConfig::getMaxSizeBody() const
{
    return (this->max_size_body_);
}

const std::vector<LocationConfig> &ServerConfig::getLocations() const
{
    return (this->locations_);
}

const std::vector<int> &ServerConfig::getListen() const
{
    return (this->listen_);
}

const std::map<int,std::string> &ServerConfig::getErrorPage() const
{
    return (this->error_page_);
}

const std::vector<std::string> &ServerConfig::getIndexFiles() const
{
    return (this->index_files_);
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------



void	ServerConfig::setRoot(std::string const &root)
{
    this->root_ = root;
}

void	ServerConfig::setMaxSizeBody(size_t const max_size_body)
{
    this->max_size_body_= max_size_body;
}

void	ServerConfig::addLocation(LocationConfig const &location)
{
    this->locations_.push_back(location);
}


void ServerConfig::addListen(std::string const &port)
{
    std::istringstream iss(port);
    int n;
    char c;

    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid listen value");

    if (n <= 0 || n > 65535)
        throw std::runtime_error("Port out of range");

    listen_.push_back(n);
}

void	ServerConfig::setErrorPage(std::map<int, std::string> const &error_page)
{
    this->error_page_ = error_page;
}

void    ServerConfig::addIndexFiles(std::string const &index_file)
{
    this->index_files_.push_back(index_file);
}