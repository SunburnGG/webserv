/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGIdata.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/15 18:58:13 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/16 03:32:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CGIdata.hpp"

CGIdata::CGIdata() : 
	parentRead_(-1), parentWrite_(-1),
	childRead_(-1), childWrite_(-1),
	pid_(-1), body_(), bytesSent_(0), response_() {
}

CGIdata::~CGIdata() {
}

int const	&CGIdata::getParentRead() const {
	return (this->parentRead_);
}

int const	&CGIdata::getParentWrite() const {
	return (this->parentWrite_);
}

int const	&CGIdata::getChildRead() const {
	return (this->childRead_);
}

int const	&CGIdata::getChildWrite() const {
	return (this->childWrite_);
}

int const	&CGIdata::getPid() const {
	return (this->pid_);
}

void	CGIdata::setParentRead(int const &fd) {
	this->parentRead_ = fd;
}

void	CGIdata::setParentWrite(int const &fd) {
	this->parentWrite_ = fd;
}

void	CGIdata::setChildRead(int const &fd) {
	this->childRead_ = fd;
}

void	CGIdata::setChildWrite(int const &fd) {
	this->childWrite_ = fd;
}

void	CGIdata::setBody(std::string const &body) {
	this->body_ = body;
}

void	CGIdata::setPid(int const &pid) {
	this->pid_ = pid;
}

time_t const	&CGIdata::getStartTime() const {
	return (this->startTime_);
}

void	CGIdata::setStartTime(time_t time) {
	this->startTime_ = time;
}
