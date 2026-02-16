/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/16 14:40:19 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>

class	Request;

class	Client {

	public:
		Client();
		Client(int const &fd, Request const &request);
		Client(Client const &other);
		Client	&operator=(Client const &other);
		~Client();

		Request		getRequest() const;
		void		setRequest(std::string const &request);
		int			getClientFd() const;

	private:
		int	const	clientFd_;
		Request		&request_;

};
