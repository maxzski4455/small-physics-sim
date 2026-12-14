#include<iostream>
#include<iomanip>
#include<memory>
#include<fstream>
#include<filesystem>
#include<string>
#include<nlohmann/json.hpp>

#include"simple_spring_system.h"
#include"state.h"
#include"simulator.h"
#include"Euler.h"
#include"Semi_Implicit_Euler.h"
#include"Rk4.h"



/*
This will be an executable that is used to test the simple spring simulation.
*/

int main(int argc, char* argv[])
{
    /*
    Input config for the simulation 
    */
    std::ifstream config_input(argv[1]);
    nlohmann::json config = nlohmann::json::parse(config_input);

    /*
    Parse the config for the system 
    */
    auto config_system = config["system"];

    /*
    File for writing the results of the simulation.
    */
    std::ofstream state_out_file;


    /*
    Simple Spring System
    */
    Simple_1D_Spring<double> sys(
        config_system["x_0"],
        config_system["v_0"],
        config_system["k"],
        config_system["m"]
    );

    /*
    State Vector
    */
    State<double> x(1, 1, config.at("t_0")); // 1 object, 1 dimension, t=0

    /*
    Populating State Vector

    It would be nice to have a cleaner way of doing this. 
    One possilbe way would be to have a state constructor that accepts a 
    system and then populates the state vector accordingly.
    */
    x.get_mutuable_state() << config_system["x_0"], config_system["v_0"];

    /*
    Integrator 
    */
    std::unique_ptr<Integrator<double>> integrator;
    /*
    We need a function that handles what integrator to assign given a string. 
    */
    if(config["integrator"] == "euler")
    {
        integrator = std::make_unique<Euler<double>>();
    }
    else if(config["integrator"] == "semi_implicit_euler")
    {
        integrator = std::make_unique<Semi_Implicit_Euler<double>>();
    }
    else if(config["integrator"] == "rk4")
    {
        integrator = std::make_unique<Rk4<double>>();
    }
    /*
    Simulator
    */ 
    Simulator<double> sim(sys, std::move(integrator), x);

    /*
    Handling where the run info will be stored after the sim is complete. 
    For each run a directory will be created thatstores the simulated data and 
    it's associated config file.
    */

    /*
    Creates the directory name. The name includes the integrator and step size. 
    Format of the file name will be
        sim_name-integrator-h_size
    */
    std::ostringstream oss;
    oss << config["output_directory"].get<std::string>();
    oss << config["system"]["name"].get<std::string>() << "-";
    oss << config["integrator"].get<std::string>() << "-";
    oss << std::scientific << std::setprecision(0) << config["h"].get<double>();
    std::filesystem::path output_sim_dir = oss.str();

    // Creates directory
    std::filesystem::create_directories(output_sim_dir);

    // Copys the config and puts it in the new directory
    std::filesystem::copy_file(
        argv[1], output_sim_dir / "config.json",
        std::filesystem::copy_options::overwrite_existing);
    /*^^^^^Overwriting operation may be unnecassary^^^^^^*/

    /*
    Open file.
    We should change this so the file is opened and closed withing the run_sim()
    function.
    */
    state_out_file.open(output_sim_dir / "state.csv");
    state_out_file << "t,x,v\n"; // Column headers

    /*
    Run simulation
    */
    sim.run_sim(config.at("t_0"), config.at("t_final"), config.at("h"), &state_out_file);

    /*
    Close file 
    */
    state_out_file.close();

    return 0;
}