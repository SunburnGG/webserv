/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Errors.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 17:50:03 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/02 18:13:17 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERRORS_HPP
# define ERRORS_HPP

# include "../response/Response.hpp"
# include "../Parsing/ConfigResolver.hpp"

std::string	sendError(int statusCode, ResolvedConfig &resolvedConfig, std::string &version);

#endif