/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 16:09:01 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/05 15:51:46 by mlaurent         ###   ########.fr       */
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

Client::Client(int fd, int port) : clientFd_(fd), port_(port), bytesSent_(0), requestBuffer_(), responseBuffer_(), state_(READING) 
{
    return ;
}

Client::Client(Client const &other)
{
    (void)other;
    return ;
}


Client &Client::operator=(Client const &other)
{
    (void)other;
    return (*this);
}

Client::~Client() 
{
    return ;
}


int Client::getFd() const 
{ 
    return clientFd_; 
}

int Client::getPort() const 
{ 
    return port_; 
}

size_t Client::getBytesSent() const 
{ 
    return bytesSent_; 
}

ClientState Client::getState() const 
{ 
    return state_; 
}

const std::string& Client::getRequestRaw() const 
{ 
    return requestBuffer_; 
}

const std::string& Client::getResponse() const 
{ 
    return responseBuffer_; 
}

const Request& Client::getRequestParsed() const 
{ 
    return requestParsed_; 
}

void Client::setState(ClientState state) 
{ 
    state_ = state; 
}

void Client::setBytesSent(size_t bytes) 
{ 
    bytesSent_ = bytes; 
}

void Client::setRequestParsed(const Request& request) 
{ 
    requestParsed_ = request; 
}

void Client::setResponse(const std::string& response) 
{ 
    responseBuffer_ = response; 
}

void Client::appendRequest(const char* data, size_t size) 
{
    requestBuffer_.append(data, size);
}