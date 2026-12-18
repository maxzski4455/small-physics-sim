#include<iostream>
#include<iomanip>
#include<memory>
#include<fstream>
#include<filesystem>
#include<string>
#include<nlohmann/json.hpp>
#include<string>

#include"config_helper.hpp"
#include"pendulum_system.h"
#include"state.h"
#include"simulator.h"
#include"Euler.h"
#include"Semi_Implicit_Euler.h"
#include"Rk4.h"
#include"simulation_helpers.h"


/*
Testing pendulum system
*/

int main(int argc, char* argv[])
{
    nlohmann::json config = load_config(argc, argv);

    /*
    Parse the config for the system 
    */
    auto config_system = config.at("system");

    /*
    Create system 
    */
    auto system = make_system(config_system);
}