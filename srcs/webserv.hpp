/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   webserv.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 14:11:16 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/18 17:09:00 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WEBSERV_HPP
# define WEBSERV_HPP

# include "./Parsing/ConfigParser.hpp"
# include "./Parsing/ConfigResolver.hpp"
# include "./Parsing/LocationConfig.hpp"
# include "./Parsing/ServerConfig.hpp"
# include "./server/Server.hpp"
# include "./client/Client.hpp"
# include "./request/Request.hpp"
# include "./response/Response.hpp"
# include "./CGI/CGI.hpp"
# include "./errors/Errors.hpp"

#endif
