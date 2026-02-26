/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGI.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 14:03:34 by dkittaya          #+#    #+#             */
/*   Updated: 2026/02/26 13:06:57 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CGI_HPP
# define CGI_HPP

# include "../response/Response.hpp"
# include "../client/Client.hpp"
# include <string>
# include <sys/stat.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
# include <string.h>
# include <exception>

class CGI {

	public:
		int static	doCGI(Client *client, char **envp);

		class ForkFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: CGI: Failed to fork");
				}
		};

		class ExecveFailure : public std::exception {
			public:
				virtual const char	*what() const throw() {
					return ("Error: CGI: Failed to execve");
				}
		};		
		
	private:
		CGI();
		CGI(CGI const &other);
		CGI	&operator=(CGI const &other);
		~CGI();
};

#endif
