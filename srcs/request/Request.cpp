/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:26:09 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 16:06:02 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"

Request::Request() {
}

Request::~Request() {
}

Request::Request(std::string &request) {

	if (request.empty())
		throw Request::IsEmptyException();

	this->method_ 		= getMethod(request);
	this->path_			= getPath(request);
	this->version_		= getVersion(request);
	this->clientData_	= getClientData(request);
}

Request::Request(Request const &other) {

	if (this != &other)
		*this = other;
}

Request	&Request::operator=(Request const &other) {
	
	if (this != &other) {
		this->method_ = other.method_;
		this->path_ = other.path_;
		this->version_ = other.path_;
		this->clientData_ = other.clientData_;
	}
	return (*this);
}

void	Request::display() const {

	std::cout << "Method      : " << this->method_ << std::endl;
	std::cout << "Path        : " << this->path_ << std::endl;
	std::cout << "Version     : " << this->version_ << std::endl;
	std::cout << "Client data : " << this->clientData_ << std::endl;
}
