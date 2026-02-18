/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 12:41:57 by mlaurent          #+#    #+#             */
/*   Updated: 2026/02/17 16:47:48 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Config.hpp"

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;

    try
    {
        Config config(argv[1]);
        

    for (size_t i = 0; i < config.getTokens().size(); i++)
    {
        std::cout << config.getTokens()[i] << std::endl;
    }

        
        // config.run();
    }
    catch (std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return (0);
}


// int	main(int argc, char *argv[])
// {
// 	if (argc > 2)
// 	{
// 		std::cerr << "Error number of arguments" << std::endl;
// 		return (1);
// 	}

//     std::string filename;

    
//     if (argc == 2)
//     {
// 	    filename = argv[1];
//     }
//     else
//     {
//         filename = "config.conf";
//     }

        
// 	std::ifstream file(filename.c_str());
// 	if (!file.is_open())
// 	{
// 		std::cerr << "Error opening file" << std::endl;
// 		return (1);
// 	}
    
//     // Config      config;
    
//     std::vector<std::string> tokens;
    
//     std::string line;
//     while (getline(file, line))
//     {
//         if (line.empty())
//             continue;
//         if (line[0] == '#')
//             continue;
//         else
//         {
//             std::istringstream iss(line);
//             std::string token;
//             while(iss >> token)
//                 tokens.push_back(token);
//         }
//     }
//     file.close();

//     // for (size_t i = 0; i < tokens.size(); i++)
//     // {
//     //     std::cout << tokens[i] << std::endl;
//     // }

// 	return (0);
// }