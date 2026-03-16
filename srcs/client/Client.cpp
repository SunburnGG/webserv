/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 16:09:01 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/16 01:11:16 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client(int fd, int port) : clientFd_(fd), port_(port), bytesSent_(0), requestBuffer_(), responseBuffer_(), state_(READING), cgi_(NULL) {
    return ;
}

Client::~Client() {
    return ;
}

int Client::getFd() const { 
    return (clientFd_); 
}

int Client::getPort() const { 
    return (port_); 
}

size_t Client::getBytesSent() const { 
    return (bytesSent_); 
}

ClientState Client::getState() const { 
    return (state_); 
}

const std::string& Client::getRequestRaw() const { 
    return (requestBuffer_); 
}

const std::string& Client::getResponse() const { 
    return (responseBuffer_); 
}

const Request& Client::getRequestParsed() const { 
    return (requestParsed_); 
}

CGIdata *Client::getCGI() const {
    return (cgi_);
}

void Client::setState(ClientState state) { 
    state_ = state; 
}

void Client::setBytesSent(size_t bytes) { 
    bytesSent_ = bytes; 
}

void Client::setRequestParsed(const Request& request) { 
    requestParsed_ = request; 
}

void Client::setResponse(const std::string& response) { 
    responseBuffer_ = response; 
}

void Client::setCGI(CGIdata *cgi) {
    cgi_ = cgi;
}

void Client::appendRequest(const char* data, size_t size) {
    requestBuffer_.append(data, size);
}