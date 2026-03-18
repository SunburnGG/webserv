/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigResolver.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 12:10:24 by mlaurent          #+#    #+#             */
/*   Updated: 2026/03/18 17:16:49 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ConfigResolver.hpp"

ResolvedConfig::ResolvedConfig() : auto_index_(false), redirect_enabled_(false), upload_enabled_(false), redirect_code_(0), max_size_body_() {};
    
ConfigResolver::ConfigResolver()
{
    return ;
}

ConfigResolver::~ConfigResolver()
{
    return ;
}

ConfigResolver::ConfigResolver(ConfigResolver const &other)
{
    (void)other;
    return ;
}

ConfigResolver &ConfigResolver::operator=(ConfigResolver const &other)
{
    (void)other;
    return (*this);
}

//--------------------------------------------------------------------

ResolvedConfig ConfigResolver::resolve(const ServerConfig &server, const LocationConfig *location)
{
    ResolvedConfig result;


    if (location && !location->getRoot().empty())
        result.root_ = location->getRoot();
    else
        result.root_ = server.getRoot();

    if (location && !location->getIndexFiles().empty())
        result.index_files_ = location->getIndexFiles();
    else
        result.index_files_ = server.getIndexFiles();
    
    if (location && location->getMaxSizeBody() != 0)
        result.max_size_body_ = location->getMaxSizeBody();
    else if (server.getMaxSizeBody() != 0)
        result.max_size_body_ = server.getMaxSizeBody();
	else
		result.max_size_body_ = MAX_SIZE_BODY;

    if (location && location->isAutoIndexEnabled())
        result.auto_index_ = location->isAutoIndexEnabled();
    else
        result.auto_index_ = false;

    if (location && location->isRedirectEnabled())
    {
        result.redirect_enabled_ = true;
        result.redirect_code_ = location->getRedirectCode();
        result.redirect_path_ = location->getRedirectPath();
    }
    else
        result.redirect_enabled_ = false;
    

    if (location && location->isUploadEnabled())
    {
        result.upload_enabled_ = true;
        result.upload_path_ = location->getUploadPath();
    }
    else
        result.upload_enabled_ = false;
        
    if (location)
    {
        result.methods_ = location->getMethods();
        result.path_ = location->getPath();
        result.CGI_ = location->getCgi();
    }

    result.ports_ = server.getPorts();
    result.error_page_ = server.getErrorPage();
    
	if (result.methods_.empty())
	{
		result.methods_.push_back("GET");
		result.methods_.push_back("POST");
		result.methods_.push_back("DELETE");
	}
    return (result);
}

void ConfigResolver::print(ResolvedConfig const &config)
{
    std::cout << "-------------------------------------------------------------------------" << std::endl;
    std::cout << "ResolvedConfig:" << std::endl;

    std::cout << "  path: " << config.path_ << std::endl;
    std::cout << "  root: " << config.root_ << std::endl;
    std::cout << "  redirect path: " << config.redirect_path_ << std::endl;
    std::cout << "  upload path: " << config.upload_path_ << std::endl;
    
    std::cout << "  autoindex: " << (config.auto_index_ ? "on" : "off") << std::endl;
    std::cout << "  redirect enabled: " << (config.redirect_enabled_ ? "on" : "off") << std::endl;
    std::cout << "  upload enabled: " << (config.upload_enabled_ ? "on" : "off") << std::endl;
    
    std::cout << "  redirect code: " << config.redirect_code_ << std::endl;
    std::cout << "  max body size: " << config.max_size_body_ << std::endl;
    
    std::cout << "  methods: ";
    for (size_t i = 0; i < config.methods_.size(); ++i)
        std::cout << config.methods_[i] << " ";
    std::cout << std::endl;

    std::cout << "  index files: ";
    for (size_t i = 0; i < config.index_files_.size(); ++i)
        std::cout << config.index_files_[i] << " ";
    std::cout << std::endl;

    std::cout << "  CGI:" << std::endl;
    for (std::map<std::string, std::string>::const_iterator it = config.CGI_.begin(); it != config.CGI_.end(); ++it)
    {
        std::cout << "    " << it->first << " -> " << it->second << std::endl;
    }

    std::cout << "  error pages:" << std::endl;
    for (std::map<int, std::string>::const_iterator it = config.error_page_.begin(); it != config.error_page_.end(); ++it)
    {
        std::cout << "    " << it->first << " -> " << it->second << std::endl;
    }
    std::cout << "End ResolvedConfig" << std::endl;
        std::cout << "-------------------------------------------------------------------------" << std::endl;
    std::cout << std::endl;
}