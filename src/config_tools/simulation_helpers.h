#pragma once

#include<memory>
#include<nlohmann/json.hpp>
#include<string>

#include "core/system.h"
#include "systems/simple_spring_system.h"
#include "systems/pendulum_system.h"
#include "systems/sliding_puck_system.h"
#include "core/integrator.h"
#include "integrators/Rk4.h"
#include "integrators/Euler.h"
#include "integrators/Semi_Implicit_Euler.h"


/*
Functions used for creating systems based on a given config file
*/

/*
Used when constructing simulations. The function will return a smart pointer to
a specific system. This can then be passed to the simulation constructor.
*/
std::unique_ptr<System<double>> make_system(const nlohmann::json& system_config)
{
    const std::string system_name = system_config.at("name").get<std::string>();
    if(system_name == "simple_spring")
    {
        return std::make_unique<Simple_1D_Spring<double>>(system_config);
    }
    if(system_name == "pendulum")
    {
        return std::make_unique<Pendulum_System<double>>(system_config);
    }
    if(system_name == "sliding_puck")
    {
        return std::make_unique<Sliding_Puck_System<double>>(system_config);
    }
    throw std::invalid_argument("Unkown system: " + system_name);
}

/*

*/
std::unique_ptr<Integrator<double>> make_integrator(
    const nlohmann::json& config
)
{
    const std::string integrator = config.at("integrator").get<std::string>();
    if(integrator == "rk4")
    {
        return std::make_unique<Rk4<double>>();
    }
    if(integrator == "euler")
    {
        return std::make_unique<Euler<double>>();
    }
    if(integrator == "semi_implicit_euler")
    {
        return std::make_unique<Semi_Implicit_Euler<double>>();
    }
    throw std::invalid_argument("Unkown system: " + integrator);
}