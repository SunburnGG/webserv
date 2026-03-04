/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGI.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 14:03:34 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/04 16:19:59 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CGI_HPP
# define CGI_HPP

# include "../server/Server.hpp"
# include "../response/Response.hpp"
# include "../request/Request.hpp"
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
		std::string static	doCGI(Client *client, ResolvedConfig &resolvedConfig);
		char		static	**buildEnv(Request &request);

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

		std::vector<std::string> static createEnv(Request &request);
		char static **convertEnv(std::vector<std::string> &vectEnv);
		void static	deleteEnv(char **envp);
		std::string	static buildCGIResponse(std::string &version, int statusCode, std::string &body);
};

#endif
