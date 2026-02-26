/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 16:09:01 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 15:27:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

// Client::Client(int fd, Request request) : clientFd_(fd), request_(NULL) {
// }

// Client::~Client() {
// }

// Request	Client::getRequest() const {
// 	return (this->request_);
// }

// void	Client::setRequest(std::string &request) {
// 	this->request_ = request;
// }

// int	Client::getClientFd() const {
// 	return (this->clientFd_);
// }

Client::Client(int fd, int port) : clientFd_(fd), port_(port), bytesSent_(0), requestBuffer_(), responseBuffer_(), state_(READING) {
}

Client::~Client() {
}
