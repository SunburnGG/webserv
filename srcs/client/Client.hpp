/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 15:28:31 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <string>
# include "../request/Request.hpp"

// class	Request;

// class	Client {

// 	public:
// 		Client(int fd, Request request);
// 		~Client();

// 		Request		getRequest() const;
// 		void		setRequest(std::string &request);
// 		int			getClientFd() const;

// 	private:
// 		Client();
// 		Client(Client const &other);
// 		Client	&operator=(Client const &other);
		
// 		int	const	clientFd_;
// 		Request		request_;

// };

enum ClientState {
	READING,
	WRITING,
	CLOSED
};

class Client {

	public:
		Client(int fd, int port);
		~Client();
	
		int const			&getFd(void)			const		{ return (this->clientFd_); };
		int const			&getPort(void)			const		{ return (this->port_); };
		size_t const		&getBytesSent(void)		const		{ return (this->bytesSent_); };
		std::string	const	&getRequestRaw(void)	const 		{ return (this->requestBuffer_); };
		std::string	const	getResponse(void)		const		{ return (this->responseBuffer_); };
		ClientState	const	&getState(void)			const		{ return (this->state_); };
		Request const		&getRequestParsed(void)	const		{ return (this->requestParsed_); };

		void				setState(ClientState state)			{ this->state_ = state; };
		void				setBytesSent(int bytes)				{ this->bytesSent_ = bytes; };
		void				setRequestParsed(Request request)	{ this->requestParsed_ = request; };
		void				setResponse(std::string	response)	{ this->responseBuffer_ = response; };

		void				appendRequest(char *str, int size)	{ this->requestBuffer_.append(str, size); };

	private:
		Client();
		Client(Client const &other);
		Client	&operator=(Client const &other);

		int			clientFd_;
		int			port_;
		size_t		bytesSent_;
		std::string	requestBuffer_;
		std::string	responseBuffer_;
		ClientState	state_;
		Request		requestParsed_;
};

#endif
