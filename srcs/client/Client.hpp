/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/20 12:35:46 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <string>
# include "../request/Request.hpp"
# include "../CGI/CGIdata.hpp"

class CGIdata;

enum ClientState {
	READING,
	WRITING,
    CGI_INIT,
    CGI_READING,
    CGI_WRITING
};

class Client {
    
    public:
        Client(int fd, int port);
        ~Client();

        int			getFd() const;
        int			getPort() const;
        size_t		getBytesSent() const;
        ClientState	getState() const;

        const std::string &getRequestRaw() const;
        const std::string &getResponse() const;
        const Request &getRequestParsed() const;
        
        void setState(ClientState state);
        void setBytesSent(size_t bytes);
        void setRequestParsed(const Request &request);
        void setResponse(const std::string &response);

        CGIdata *getCGI() const;
        void 	setCGI(CGIdata *cgi);

        void appendRequest(const char* data, size_t size);

    private:
        Client(Client const &other);
        Client& operator=(Client const &other);

        int clientFd_;
        int port_;
        size_t bytesSent_;

        std::string requestBuffer_;
        std::string responseBuffer_;

        ClientState state_;
        Request     requestParsed_;

        CGIdata     *cgi_;
};

#endif
