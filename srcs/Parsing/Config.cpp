/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Config.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 13:22:47 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/17 17:59:45 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Config.hpp"

std::vector<std::string>    file_to_tokens(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Cannot open config file");

    std::vector<std::string> tokens;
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
                    tokens.push_back(current);
                    current.clear();
                }
                tokens.push_back(std::string(1, line[i]));
            }
            else if (std::isspace(line[i]))
            {
                if (!current.empty())
                {
                    tokens.push_back(current);
                    current.clear();
                }
            }
            else
            {
                current += line[i];
            }
        }
        if (!current.empty())
            tokens.push_back(current);
    }

    if (tokens.empty())
        throw std::runtime_error("Empty config file");
        
    file.close();
    return tokens;
}

void    validate_braces(std::vector<std::string> const &tokens)
{
    int depth = 0;
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (tokens[i] == "{")
            depth++;
        else if (tokens[i] == "}")
        {
            depth--;
            if (depth < 0)
                throw std::runtime_error("Unexpected closing brace");
        }
    }
    if (depth != 0)
        throw std::runtime_error("Unclosed brace");
}

void    validate_blocks(std::vector<std::string> const &tokens)
{
    std::vector<std::string> block;
    
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (tokens[i] == "server")
        {
            if (i + 1 >= tokens.size() || tokens[i + 1] != "{")
                throw std::runtime_error("Invalid server block  !");
            block.push_back(tokens[i]);
        }
        else if (tokens[i] == "location")
        {
            if (block.empty() || block.back() != "server")
                throw std::runtime_error("Location block outside server block");
            if (i + 2 >= tokens.size() || tokens[i + 2] != "{")
                throw std::runtime_error("Invalid server block");
            block.push_back(tokens[i]);
        }
        else if (tokens[i] == "}")
        {
            if (block.empty())
                throw std::runtime_error("Invalid block");
            block.pop_back();
        }
    }
    if (!block.empty())
        throw std::runtime_error("Unclosed block detected");
}

//------------------------------------------------------------------------------------------------

Config::Config(const std::string &filename)
{
    tokens_ = file_to_tokens(filename);
    validate_braces(tokens_);
    validate_blocks(tokens_);

}

Config::~Config(void)
{
    
}

std::vector<std::string> const Config::getTokens(void) const
{
    return (tokens_);
}