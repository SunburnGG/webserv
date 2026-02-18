/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   LocationConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 15:22:46 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/18 16:11:53 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "LocationConfig.hpp"

LocationConfig::LocationConfig()
{
    
}

LocationConfig::~LocationConfig()
{
    
}

void    LocationConfig::setPath(std::string const &path)
{
    this->path_ = path;
}