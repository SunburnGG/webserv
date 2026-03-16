/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CGIdata.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/15 18:38:23 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/16 03:32:27 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CGIDATA_HPP
# define CGIDATA_HPP

# include "CGI.hpp"
# include <ctime>

class CGIdata {

	public:
		CGIdata();
		~CGIdata();
	
		int const	&getParentRead() const;
		int const	&getParentWrite() const;
		int const	&getChildRead() const;
		int const	&getChildWrite() const;
		int const	&getPid() const;

		void	setParentRead(int const &fd);
		void	setParentWrite(int const &fd);
		void	setChildRead(int const &fd);
		void	setChildWrite(int const &fd);
		void	setBody(std::string const &body);
		void	setPid(int const &fd);

		time_t const	&getStartTime() const;
		void			setStartTime(time_t time);

	private:
		CGIdata(CGIdata &other);
		CGIdata &operator=(CGIdata &other);

		int			parentRead_;
		int			parentWrite_;
		int			childRead_;
		int			childWrite_;
		pid_t		pid_;
		std::string	body_;
		size_t		bytesSent_;
		std::string	response_;
		
		time_t		startTime_;
};

#endif
