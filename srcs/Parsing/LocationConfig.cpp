/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   LocationConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/26 17:01:16 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "LocationConfig.hpp"

LocationConfig::LocationConfig() : auto_index_(false), redirect_enabled_(false), upload_enabled_(false), redirect_code_(0), max_size_body_(1000000)
{
    return ;
}

LocationConfig::~LocationConfig()
{
    return ;
}

LocationConfig::LocationConfig(const LocationConfig &other) : 
    path_(other.path_),
    root_(other.root_),
    redirect_path_(other.redirect_path_),
    upload_path_(other.upload_path_),
    auto_index_(other.auto_index_),
    redirect_enabled_(other.redirect_enabled_),
    upload_enabled_(other.upload_enabled_),
    redirect_code_(other.redirect_code_), 
    max_size_body_(other.max_size_body_),
    methods_(other.methods_),
    index_files_(other.index_files_),
    CGI_(other.CGI_)
{
    return ;
}

LocationConfig &LocationConfig::operator=(const LocationConfig& other)
{
    if (this != &other)
    {
        path_ = other.path_;
        root_ = other.root_;
        redirect_path_ = other.redirect_path_;
        upload_path_ = other.upload_path_;
        auto_index_ = other.auto_index_;
        redirect_enabled_ = other.redirect_enabled_;
        max_size_body_ = other.max_size_body_;
        upload_enabled_ = other.upload_enabled_;
        redirect_code_ = other.redirect_code_;
        methods_ = other.methods_;
        index_files_ = other.index_files_;
        CGI_ = other.CGI_;
    }
    return (*this);
}


//--------------------------------------------------------------------
//-----------------------------------------------------------------------

const std::string &LocationConfig::getPath() const
{
    return (this->path_);
}

const std::string &LocationConfig::getRoot() const
{
    return (this->root_);
}

const std::string &LocationConfig::getRedirectPath() const
{
    return (this->redirect_path_);
}

const std::string &LocationConfig::getUploadPath() const
{
    return (this->upload_path_);
}

bool LocationConfig::isAutoIndexEnabled() const
{
    return (this->auto_index_);
}

bool LocationConfig::isRedirectEnabled() const
{
    return (this->redirect_enabled_);
}

bool LocationConfig::isUploadEnabled() const
{
    return (this->upload_enabled_);
}

int LocationConfig::getRedirectCode() const
{
    return (this->redirect_code_);
}

size_t LocationConfig::getMaxSizeBody() const
{
    return (this->max_size_body_);
}

const std::vector<std::string> &LocationConfig::getMethods() const
{
    return (this->methods_);
}

const std::vector<std::string> &LocationConfig::getIndexFiles() const
{
    return (this->index_files_);
}

const std::map<std::string,std::string> &LocationConfig::getCgi() const
{
    return (this->CGI_);
}

//-----------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void    LocationConfig::setPath(std::string const &path)
{
    this->path_ = path;
}

void    LocationConfig::setRoot(std::string const &root)
{
    this->root_ = root;
}

void    LocationConfig::setRedirectPath(std::string const &redirect_target)
{
    this->redirect_path_ = redirect_target;
}

void    LocationConfig::setUploadPath(std::string const &upload_path)
{
    this->upload_path_ = upload_path;
}

void    LocationConfig::setAutoIndex(bool value)
{
    this->auto_index_ = value;
}

void    LocationConfig::setRedirectEnabled(bool value)
{
    this->redirect_enabled_= value;
}

void    LocationConfig::setUploadEnabled(bool value)
{
    this->upload_enabled_ = value;
}

void    LocationConfig::setRedirectCode(std::string const &redirect_code)
{
    std::istringstream iss(redirect_code);
    int n;
    char c;
    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid redirect code");
    if (n < 300 || n >= 400)
        throw std::runtime_error("Redirect code must be 3xx");
    this->redirect_code_ = n;
}

void	LocationConfig::setMaxSizeBody(std::string const max_size_body)
{
    std::istringstream iss(max_size_body);
    size_t n;
    char c;
    if (!(iss >> n) || (iss >> c))
        throw std::runtime_error("Invalid max size body value");
    
    this->max_size_body_= n;
}

void    LocationConfig::addMethods(std::string const &method)
{
    if (method == "GET" || method == "POST" || method == "DELETE")
        this->methods_.push_back(method);
    else
        throw std::runtime_error("Invalid method in location");
}

void    LocationConfig::addIndexFiles(std::string const &index_file)
{
    this->index_files_.push_back(index_file);
}

void    LocationConfig::addCGI(std::string const &extension, std::string const &path)
{
    this->CGI_[extension] = path;
}

void LocationConfig::print() const
{
    std::cout << "Location:" << std::endl;
    
    std::cout << "  path: " << path_ << std::endl;
    std::cout << "  root: " << root_ << std::endl;
    std::cout << "  redirect path: " << redirect_path_ << std::endl;
    std::cout << "  upload path: " << upload_path_ << std::endl;
    
    std::cout << "  autoindex: " << (auto_index_ ? "on" : "off") << std::endl;
    std::cout << "  redirect enabled: " << (redirect_enabled_ ? "on" : "off") << std::endl;
    std::cout << "  upload enabled: " << (upload_enabled_ ? "on" : "off") << std::endl;
    
    std::cout << "  redirect code: " << redirect_code_ << std::endl;
    std::cout << "  max body size: " << max_size_body_ << std::endl;
    

    std::cout << "  methods: ";
    for (size_t i = 0; i < methods_.size(); ++i)
        std::cout << methods_[i] << " ";
    std::cout << std::endl;

    std::cout << "  index files: ";
    for (size_t i = 0; i < index_files_.size(); ++i)
        std::cout << index_files_[i] << " ";
    std::cout << std::endl;

    std::cout << "  CGI:" << std::endl;
    for (std::map<std::string, std::string>::const_iterator it = CGI_.begin(); it != CGI_.end(); ++it)
    {
        std::cout << "    " << it->first << " -> " << it->second << std::endl;
    }
}