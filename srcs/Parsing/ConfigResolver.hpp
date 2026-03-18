/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigResolver.hpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 12:06:12 by mlaurent          #+#    #+#             */
/*   Updated: 2026/03/18 17:27:59 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIGRESOLVER_HPP
# define CONFIGRESOLVER_HPP

# include "ConfigParser.hpp"

# define MAX_SIZE_BODY 100000

# define DEBUG 1

struct ResolvedConfig
{
    ResolvedConfig();
    std::string path_;
    std::string root_;
    std::string redirect_path_;
    std::string upload_path_;
    
    bool auto_index_;
    bool redirect_enabled_;
    bool upload_enabled_;
    
    int redirect_code_;
    size_t max_size_body_;
    
    std::vector<std::string> methods_;
    std::vector<std::string> index_files_;
    std::vector<int> ports_;
    
    std::map<std::string, std::string> CGI_; 
    std::map<int, std::string> error_page_;
};

class ConfigResolver
{
    private:
        ConfigResolver();
        ConfigResolver(ConfigResolver const &other);
        ConfigResolver &operator=(ConfigResolver const &other);
        ~ConfigResolver();
    public:
    
        static  ResolvedConfig resolve(ServerConfig const &server, LocationConfig const *location);
        static  void print(ResolvedConfig const &config);
};

#endif
