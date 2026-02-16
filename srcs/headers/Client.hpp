/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 14:12:46 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>

class	Request {

	public:
		Request(std::string	&request);
		Request(Request const &other);
		Request	&operator=(Request const &other);
		~Request();

	private:
		std::string	method_;
		std::string	path_;
		std::string	version;
		
};

class	Client {

	public:
		Client();
		Client(int const &fd);
		Client(Client const &other);
		Client	&operator=(Client const &other);
		~Client();

		Request		getRequest() const;
		void		setRequest(std::string const &request);
		int			getClientFd() const;

	private:
		int	const	clientFd_;
		Request		request_;

};
