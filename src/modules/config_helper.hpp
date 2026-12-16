#pragma once

#include<iostream>
#include<string>
#include<fstream>
#include<nlohmann/json.hpp>

/*
Helper function used to read a config file to run a simulation.
The input will be either a path to a config.json or the literal config.json
*/
nlohmann::json load_config(int argc, char* argv[])
{
    if(argc < 2 || std::string(argv[1]) == "-")
    {
        // We read from the command line if no path is given
        return nlohmann::json::parse(std::cin);
    }
    else
    {
        // Follow the path to access the config
        std::ifstream config_file(argv[1]);
         
        // Check to see if the file will open
        if(!(config_file))
        {
            throw std::runtime_error("Cannot open the config file.");
        }
        
        return nlohmann::json::parse(config_file);
    }

}
