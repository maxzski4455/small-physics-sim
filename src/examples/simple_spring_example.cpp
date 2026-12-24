#include<iostream>
#include<iomanip>
#include<memory>
#include<fstream>
#include<filesystem>
#include<string>
#include<nlohmann/json.hpp>
#include<string>

#include "config_tools/config_helper.hpp"
#include "systems/simple_spring_system.h"
#include "core/state.h"
#include "core/simulator.h"
#include "integrators/Euler.h"
#include "integrators/Semi_Implicit_Euler.h"
#include "integrators/Rk4.h"
#include "config_tools/simulation_helpers.h"

/*
This will be an executable that is used to test the simple spring simulation.
*/

int main(int argc, char* argv[])
{
    /*
    Input config for the simulation 
    */
    nlohmann::json config = load_config(argc, argv);

    /*
    Parse the config for the system 
    */
    auto config_system = config.at("system");

    /*
    Create system 
    */
    auto system = make_system(config_system);

    /*
    Create state
    */
    State<double> x = system->initial_state(config_system, config.at("t_0"));

    /*
    Integrator 
    */
    std::unique_ptr<Integrator<double>> integrator = make_integrator(
        config
    );

    /*
    File for writing the results of the simulation.
    */
    
    std::ofstream state_out_file;

    /*
    Simulator
    Instead of passing all the objects to the simulator could we just pass the
    simulator a config and then build the objects from there?
    */ 
    Simulator sim(*system, std::move(integrator), x); 

    /*
    Handling where the run info will be stored after the sim is complete. 
    For each run a directory will be created thatstores the simulated data and 
    it's associated config file.
    */

    /*
    Creates the directory for the simulation name. 
    The directory will have the format
        sim_name-integrator-t_0-t_final-starting_h_sizes
    */
    std::ostringstream oss;
    oss << config["output_directory"].get<std::string>() ;
    oss << config["system"]["name"].get<std::string>() << "-";
    oss << config["integrator"].get<std::string>() << "-";
    oss << config["t_0"] << "-";
    oss << config["t_final"] << "-";
    oss << std::scientific << std::setprecision(0) << config["h"].get<double>();
    
    // Path ot directory
    std::filesystem::path output_sim_dir = oss.str();

    // Creates directory
    std::filesystem::create_directories(output_sim_dir);

    // Write the config used for the simulation into its own directory.
    std::ofstream(output_sim_dir / "config.json") << config.dump(4);

    /*
    Open file.
    We should change this so the file is opened and closed withing the run_sim()
    function.
    */
    state_out_file.open(output_sim_dir / "state.csv");
    state_out_file << "t,x,v,E\n"; // Column headers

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