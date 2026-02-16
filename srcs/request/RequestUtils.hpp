/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestUtils.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:46:46 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 15:06:40 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REQUESTUTILS_HPP
# define REQUESTUTILS_HPP

# include <string>
# include "Request.hpp"

std::string	getMethod(std::string &request);
std::string	getPath(std::string &request);
std::string	getVersion(std::string &request);
std::string	getClientData(std::string &request);

#endif
