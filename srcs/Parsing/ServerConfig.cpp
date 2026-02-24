/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:23:32 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/24 16:40:53 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerConfig.hpp"

ServerConfig::ServerConfig() : max_size_body_(0)
{
    return ;
}

ServerConfig::~ServerConfig()
{
    return ;
}

ServerConfig::ServerConfig(ServerConfig const &other) :  
    max_size_body_(other.max_size_body_),
    root_(other.root_), 
    ports_(other.ports_),
    index_files_(other.index_files_),
    error_page_(other.error_page_),
    locations_(other.locations_)
{
    return ;
}

ServerConfig &ServerConfig::operator=(ServerConfig const &other)
{
    if (this != &other)
    {
        max_size_body_ = other.max_size_body_;
        root_ = other.root_;
        ports_ = other.ports_;
        index_files_ = other.index_files_;
        error_page_ = other.error_page_;
        locations_ = other.locations_;
    }
    return (*this);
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

const std::vector<int> &ServerConfig::getPorts() const
{
    return (this->ports_);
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

void	ServerConfig::setMaxSizeBody(std::string const max_size_body)
{
    std::istringstream iss(max_size_body);
    size_t n;
    char c;
    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid max size body value");
    
    this->max_size_body_= n;
}

void	ServerConfig::addLocation(LocationConfig const &location)
{
    this->locations_.push_back(location);
}

void    ServerConfig::addListen(std::string const &port)
{
    std::istringstream iss(port);
    int n;
    char c;

    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid listen value");

    if (n <= 0 || n > 65535)
        throw std::runtime_error("Port out of range");
    if (find(ports_.begin(), ports_.end(), n) != ports_.end())
        throw std::runtime_error("Duplicate listen port");
    ports_.push_back(n);
}

void    ServerConfig::addErrorPage(const std::string &code, const std::string& path)
{
    std::istringstream iss(code);
    int n;
    char c;
    
    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid listen value");
        
    error_page_[n] = path;
}

// void	ServerConfig::setErrorPage(std::map<int, std::string> const &error_page)
// {
//     this->error_page_ = error_page;
// }

void    ServerConfig::addIndexFiles(std::string const &index_file)
{
    this->index_files_.push_back(index_file);
}

void    ServerConfig::validateServer() const
{
    if (ports_.empty())
        throw std::runtime_error("Server must have at least one listen directive");

    if (root_.empty())
        throw std::runtime_error("Server must define root");
}

bool    ServerConfig::listenOn(int port) const
{
    for (size_t i = 0; i < ports_.size(); ++i)
    {
        if (ports_[i] == port)
            return (true);
    }
    return (false);
}

const LocationConfig *ServerConfig::findLocation(std::string const &uri) const
{
    const LocationConfig *best = NULL;
    size_t longest = 0;

    for (size_t i = 0; i < locations_.size(); ++i)
    {
        const std::string &path = locations_[i].getPath();
        if (uri.compare(0, path.length(), path) == 0 && (uri.length() == path.length() || uri[path.length()] == '/'))
        {
            if (path.length() > longest)
            {
                best = &locations_[i];
                longest = path.length();
            }
        }
    }
    return (best);
}

void ServerConfig::print() const
{
    std::cout << "Server:" << std::endl;
    std::cout << "  root: " << root_ << std::endl;
    std::cout << "  max_body_size: " << max_size_body_ << std::endl;

    std::cout << "  port: ";
    for (size_t i = 0; i < ports_.size(); ++i)
        std::cout << ports_[i] << " ";
    std::cout << std::endl;

    std::cout << "  index files: ";
    for (size_t i = 0; i < index_files_.size(); ++i)
        std::cout << index_files_[i] << " ";
    std::cout << std::endl;

    std::cout << "  error pages:" << std::endl;
    for (std::map<int, std::string>::const_iterator it = error_page_.begin(); it != error_page_.end(); ++it)
    {
        std::cout << "    " << it->first << " -> " << it->second << std::endl;
    }

    std::cout << "  Locations:" << std::endl;
    for (size_t i = 0; i < locations_.size(); ++i)
    {
        locations_[i].print();
    }
}