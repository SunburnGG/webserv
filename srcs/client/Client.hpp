/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 14:00:05 by dkittaya          #+#    #+#             */
/*   Updated: 2026/03/09 12:52:55 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <string>
# include "../request/Request.hpp"

enum ClientState {
	READING,
	WRITING,
	CLOSED
};

class Client {
    
    public:
        Client(int fd, int port);
        ~Client();

        int getFd() const;
        int getPort() const;
        size_t getBytesSent() const;
        ClientState getState() const;

        const std::string &getRequestRaw() const;
        const std::string &getResponse() const;
        const Request &getRequestParsed() const;

        void setState(ClientState state);
        void setBytesSent(size_t bytes);
        void setRequestParsed(const Request &request);
        void setResponse(const std::string &response);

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
        Request requestParsed_;
};

#endif
