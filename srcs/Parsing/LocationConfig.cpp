/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   LocationConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/19 15:28:19 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "LocationConfig.hpp"

LocationConfig::LocationConfig()
{
    
}

LocationConfig::~LocationConfig()
{
    
}

LocationConfig::LocationConfig(const LocationConfig& other)
    : path_(other.path_),
      root_(other.root_),
      redirect_target_(other.redirect_target_),
      upload_path_(other.upload_path_),
      auto_index_(other.auto_index_),
      redirect_enabled_(other.redirect_enabled_),
      upload_enabled_(other.upload_enabled_),
      redirect_code_(other.redirect_code_),
      methods_(other.methods_),
      index_files_(other.index_files_),
      CGI_(other.CGI_)
{
}

LocationConfig& LocationConfig::operator=(const LocationConfig& other)
{
    if (this != &other)
    {
        path_ = other.path_;
        root_ = other.root_;
        redirect_target_ = other.redirect_target_;
        upload_path_ = other.upload_path_;
        auto_index_ = other.auto_index_;
        redirect_enabled_ = other.redirect_enabled_;
        upload_enabled_ = other.upload_enabled_;
        redirect_code_ = other.redirect_code_;
        methods_ = other.methods_;
        index_files_ = other.index_files_;
        CGI_ = other.CGI_;
    }
    return *this;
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

const std::string &LocationConfig::getRedirectTarget() const
{
    return (this->redirect_target_);
}

const std::string &LocationConfig::getUploadPath() const
{
    return (this->upload_path_);
}

bool LocationConfig::isAutoindexEnabled() const
{
    return (this->auto_index_);
}

bool LocationConfig::hasRedirect() const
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

void    LocationConfig::setRedirectTarget(std::string const &redirect_target)
{
    this->redirect_target_ = redirect_target;
}

void    LocationConfig::setUploadPath(std::string const &upload_path)
{
    this->upload_path_ = upload_path;
}

void    LocationConfig::setAutoIndex(bool value)
{
    this->auto_index_ = value;
}

void    LocationConfig::setRedirect_enabled(bool value)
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
    this->redirect_code_ = n;
}

void    LocationConfig::addMethods(std::string const &method)
{
    this->methods_.push_back(method);
}

void    LocationConfig::addIndexFiles(std::string const &index_file)
{
    this->index_files_.push_back(index_file);
}

void    LocationConfig::addCGI(std::string const &extension, std::string const &path)
{
    std::pair<std::string, std::string> insert(extension, path);
    this->CGI_.insert(insert);
}
