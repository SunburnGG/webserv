/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ConfigParser.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 13:22:47 by mlaurent          #+#    #+#             */
/*   Updated: 2026/03/20 14:20:21 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ConfigParser.hpp"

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

ConfigParser::ConfigParser(ConfigParser const &other) : filename_(other.filename_), tokens_(other.tokens_) , servers_(other.servers_), current_token_(other.current_token_)
{
    return ;
}

ConfigParser &ConfigParser::operator=(ConfigParser const &other)
{
    if (this != &other)
    {
        filename_ = other.filename_;
        tokens_ = other.tokens_;
        servers_ = other.servers_;
        current_token_ = other.current_token_;
    }
    return (*this);
}

//----------------------------------------------------------------------------------------------------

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
    std::string directive = collectToken();

    if (directive == "root")
    {
        location.setRoot(collectToken());
        if (location.getRoot()[0] != '.')
            throw std::runtime_error("Missing '.' in root path in location block");
        if (location.getRoot()[location.getRoot().size() - 1] == '/')
            throw std::runtime_error("Extra '/' at the end of root path in location block");
        expect(";");
    }
    else if (directive == "autoindex")
    {
        location.setAutoIndex(collectToken() == "on");
        expect(";");
    }
    else if (directive == "index")
    {
        while (GetCurrentToken() != ";")
        {
            if (GetCurrentToken() == "}")
                throw std::runtime_error("Missing ';' before closing brace");
            location.addIndexFiles(collectToken());
        }
        expect(";");
    }
    else if (directive == "allow_methods")
    {
		// if (GetCurrentToken() == ";")
		// 	throw std::runtime_error("Missing methods in allow_methods directive");
        while (GetCurrentToken() != ";")
        {
            if (GetCurrentToken() == "}")
                throw std::runtime_error("Missing ';' before closing brace");
            location.addMethods(collectToken());
        }
        expect(";");
    }
    else if (directive == "client_max_body_size")
    {
            location.setMaxSizeBody(collectToken());
            expect(";");
    }
    else if (directive == "upload_path")
    {
        location.setUploadPath(collectToken());
        if (location.getUploadPath()[0] != '.')
            throw std::runtime_error("Missing '.' in upload path in location block");
        if (location.getUploadPath()[location.getUploadPath().size() - 1] == '/')
            throw std::runtime_error("Extra '/' at the end of upload path in location block");
        expect(";");
    }
    else if (directive == "return")
    {
        location.setRedirectCode(collectToken());
        location.setRedirectPath(collectToken());
		location.setRedirectEnabled(true);
        expect(";");
    }
    else if (directive == "cgi_pass")
    {
        std::string extension = collectToken();
        if (extension[0] != '.')
            throw std::runtime_error("Missing extension in cgi path in location block");
        std::string path = collectToken();
        location.addCGI(extension, path);
        if (path[0] != '.')
            throw std::runtime_error("Missing '.' in cgi path in location block");
        if (path[path.size() - 1] == '/')
            throw std::runtime_error("Extra '/' at the end of cgi path in location block");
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
    
    std::string path = collectToken();
    location.setPath(path);
    if (location.getPath().size() > 1 && location.getPath()[location.getPath().size() - 1] == '/')
        throw std::runtime_error("Extra '/' at the end of location path");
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
        std::string directive = collectToken();
        if (directive == "listen")
        {
            std::string port = collectToken();
            expect(";");
            server.addListen(port);
        }
        else if (directive == "root")
        {
            server.setRoot(collectToken());
            if (server.getRoot()[0] != '.')
                throw std::runtime_error("Missing '.' in root path in server block");
            if (server.getRoot()[server.getRoot().size() - 1] == '/')
                throw std::runtime_error("Extra '/' at the end of root path in server block");
            expect(";");
        }
        else if (directive == "index")
        {
            while (GetCurrentToken() != ";")
            {
                if (GetCurrentToken() == "}")
                    throw std::runtime_error("Missing ';' before closing brace");
                server.addIndexFiles(collectToken());
            }
            expect(";");
        }
        else if (directive == "error_page")
        {
            std::string code = collectToken();
            std::string path = collectToken();
            server.addErrorPage(code, path);
            if (path[0] != '.')
                throw std::runtime_error("Missing '.' in error_page path in server block");
            if (path[path.size() - 1] == '/')
                throw std::runtime_error("Extra '/' at the end of error path in server block");
            expect(";");
        }
        else if (directive == "client_max_body_size")
        {
            server.setMaxSizeBody(collectToken());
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
    server.validateServer();
    return server;
}


void ConfigParser::parse_tokens()
{
    while (current_token_ < tokens_.size())
    {
        if (GetCurrentToken() == "server")
            servers_.push_back(parse_server());
        else
            throw std::runtime_error("Not a server block in config");
    }
}


//------------------------------------------------------------------------------------------------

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


std::string ConfigParser::collectToken()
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


void ConfigParser::printServers() const
{
    for (size_t i = 0; i < servers_.size(); ++i)
    {
        servers_[i].print();
        std::cout << "---------------------------------" << std::endl;
    }
}