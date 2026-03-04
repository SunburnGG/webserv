/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Errors.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 17:51:16 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/02 18:13:20 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Errors.hpp"

std::string	sendError(int statusCode, ResolvedConfig &resolvedConfig, std::string &version) {

	std::ostringstream	code;
	struct stat	stats;

	code << statusCode;
	if (resolvedConfig.error_page_.count(statusCode) && stat(resolvedConfig.error_page_[statusCode].c_str(), &stats) != -1)
			return (Response::buildResponse(version, statusCode, "text/html", Response::readFile(resolvedConfig.error_page_[statusCode])));
		else
			return (Response::buildResponse(version, statusCode, "text/html", Response::readFile("./www/errors/" + code.str() + "_default.html")));
}