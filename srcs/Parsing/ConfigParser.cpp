/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigParser.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 13:22:47 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/19 16:42:27 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ConfigParser.hpp"


void   ConfigParser::file_to_tokens()
{
    std::ifstream file(filename_.c_str());
    if (!file.is_open())
        throw std::runtime_error("Cannot open config file");

    std::string line;
    
    while (getline(file, line))
    {
        size_t comment = line.find('#');
        if (comment != std::string::npos)
            line = line.substr(0, comment);

        std::string current;
        for (size_t i = 0; i < line.length(); ++i)
        {
            if (line[i] == '{' || line[i] == '}' || line[i] == ';')
            {
                if (!current.empty())
                {
                    tokens_.push_back(current);
                    current.clear();
                }
                tokens_.push_back(std::string(1, line[i]));
            }
            else if (std::isspace(line[i]))
            {
                if (!current.empty())
                {
                    tokens_.push_back(current);
                    current.clear();
                }
            }
            else
            {
                current += line[i];
            }
        }
        if (!current.empty())
            tokens_.push_back(current);
    }

    if (tokens_.empty())
        throw std::runtime_error("Empty config file");
        
    file.close();
}

void   ConfigParser::validate_braces() const
{
    int depth = 0;
    for (size_t i = 0; i < tokens_.size(); ++i)
    {
        if (tokens_[i] == "{")
            depth++;
        else if (tokens_[i] == "}")
        {
            depth--;
            if (depth < 0)
                throw std::runtime_error("Unexpected closing brace");
        }
    }
    if (depth != 0)
        throw std::runtime_error("Unclosed brace");
}

void    ConfigParser::validate_blocks() const
{
    std::vector<std::string> block;
    
    for (size_t i = 0; i < tokens_.size(); ++i)
    {
        if (tokens_[i] == "server")
        {
            if (i + 1 >= tokens_.size() || tokens_[i + 1] != "{")
                throw std::runtime_error("Invalid server block  !");
            block.push_back(tokens_[i]);
        }
        else if (tokens_[i] == "location")
        {
            if (block.empty() || block.back() != "server")
                throw std::runtime_error("Location block outside server block");
            if (i + 2 >= tokens_.size() || tokens_[i + 2] != "{")
                throw std::runtime_error("Invalid location block");
            block.push_back(tokens_[i]);
        }
        else if (tokens_[i] == "}")
        {
            if (block.empty())
                throw std::runtime_error("Invalid block");
            block.pop_back();
        }
    }
    if (!block.empty())
        throw std::runtime_error("Unclosed block detected");
}

//----------------------------------

void    ConfigParser::parse_location_directive(LocationConfig &location)
{
    std::string directive = collect_token();

    if (directive == "root")
    {
        location.setRoot(collect_token());
        expect(";");
    }
    else if (directive == "autoindex")
    {
        location.setAutoIndex(collect_token() == "on");
        expect(";");
    }
    else if (directive == "index")
    {
        while (GetCurrentToken() != ";")
        {
            location.addIndexFiles(collect_token());
        }
        expect(";");
    }
    else if (directive == "allow_methods")
    {
        while (GetCurrentToken() != ";")
            location.addMethods(collect_token());
        expect(";");
    }
    else if (directive == "cgi_pass")
    {
        std::string extension = collect_token();
        std::string path = collect_token();
        location.addCGI(extension, path);
        expect(";");
    }
    else if (directive == "location")
        throw std::runtime_error("Nested location blocks not allowed");
    else
        throw std::runtime_error("Unknow directive in location block : " + directive);
}

//-----------------------------------------------------------------------

LocationConfig ConfigParser::parse_location()
{
    LocationConfig location;
    
    std::string path = collect_token();
    location.setPath(path);
    expect("{");
    while (GetCurrentToken() != "}")
    {
        parse_location_directive(location);
    }
    expect("}");
    return location;
}


ServerConfig ConfigParser::parse_server()
{
    expect("server");
    expect("{");

    ServerConfig server;

    while (GetCurrentToken() != "}")
    {
        std::string directive = collect_token();
        if (directive == "listen")
        {
            std::string port = collect_token();
            expect(";");
            server.addListen(port);
        }
        else if (directive == "root")
        {
            server.setRoot(collect_token());
            expect(";");
        }
        else if (directive == "index")
        {
            while (GetCurrentToken() != ";")
            {
                server.addIndexFiles(collect_token());
            }
            expect(";");
        }
        else if (directive == "location")
        {
            server.addLocation(parse_location());
        }
        else
            throw std::runtime_error("Invalid directive in server block : " + directive);
    }

    expect("}");
    return server;
}


void ConfigParser::parse_tokens()
{
    for (size_t i = 0; i < tokens_.size(); ++i)
    {
        if (tokens_[i] == "server")
        {
            parse_server();
        }
    }
}


//------------------------------------------------------------------------------------------------

ConfigParser::ConfigParser(const std::string &filename) : filename_(filename), current_token_(0)
{
    file_to_tokens();
    validate_braces();
    validate_blocks();
    parse_tokens();
}

ConfigParser::~ConfigParser(void)
{
    return ;
}

std::vector<std::string> const &ConfigParser::getTokens(void) const
{
    return (tokens_);
}


std::vector<ServerConfig> const &ConfigParser::getServer(void) const
{
    return (servers_);
}

const std::string &ConfigParser::GetCurrentToken() const
{
    if (current_token_ >= tokens_.size())
        throw std::runtime_error("Unexpected end of file");

    return tokens_[current_token_];
}


std::string ConfigParser::collect_token()
{
    if (current_token_ >= tokens_.size())
        throw std::runtime_error("Unexpected end of file");

    return tokens_[current_token_++];
}


void ConfigParser::expect(const std::string &expected)
{
    if (current_token_ >= tokens_.size())
        throw std::runtime_error("Unexpected end of file");

    if (tokens_[current_token_] != expected)
        throw std::runtime_error("Expected '" + expected + "', got '" + tokens_[current_token_] + "'");

    current_token_++;
}
