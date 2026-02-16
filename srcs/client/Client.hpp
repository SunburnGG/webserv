/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 16:39:15 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>
#include "../request/Request.hpp"

class	Request;

class	Client {

	public:
		Client(int fd, Request request);
		~Client();

		Request		getRequest() const;
		void		setRequest(std::string &request);
		int			getClientFd() const;

	private:
		Client();
		Client(Client const &other);
		Client	&operator=(Client const &other);
		
		int	const	clientFd_;
		Request		request_;

};
