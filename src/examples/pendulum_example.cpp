#include<iomanip>
#include<memory>
#include<fstream>
#include<filesystem>
#include<string>
#include<nlohmann/json.hpp>
#include<string>

#include "config_tools/config_helper.hpp"
#include "systems/pendulum_system.h"
#include "core/state.h"
#include "core/simulator.h"
#include "integrators/Euler.h"
#include "integrators/Semi_Implicit_Euler.h"
#include "integrators/Rk4.h"
#include "config_tools/simulation_helpers.h"


/*
Testing pendulum system
*/

int main(int argc, char* argv[])
{
    /*
    Load config
    */
    nlohmann::json config = load_config(argc, argv);

    /*
    Create file for output
    */
    std::ofstream state_out_file;

    /*
    Creates the directory for the simulation name. 
    The directory will have the format
        sim_name-integrator-n_rods-t_0-t_final-starting_h_sizes
    */
    std::ostringstream oss;
    oss << config["output_directory"].get<std::string>() ;
    oss << config["system"]["name"].get<std::string>() << "-";
    oss << config["integrator"].get<std::string>() << "-";
    oss << config["system"]["n_rods"].get<int>() << "-";
    oss << config["t_0"] << "-";
    oss << config["t_final"] << "-";
    oss << std::scientific << std::setprecision(0) << config["h"].get<double>();

    // Path ot directory
    std::filesystem::path output_sim_dir = oss.str();
    
    // Write path name for the results directory
    config.at("output_directory") = oss.str();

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

    /*
    Parse the config for the system 
    */
    auto config_system = config.at("system");

    // Column headers for a system with 2 pendulums
    state_out_file << "t";//,theta_0,theta_1,omega_0,omega_1,E\n"; 

    /*
    Column Headers of n_rods for csv
    */
    for(int i = 0; i < config_system.at("n_rods").get<int>(); i++)
    {
        state_out_file << ",theta_" << i;
    } 
    for(int i = 0; i < config_system.at("n_rods").get<int>(); i++)
    {
        state_out_file << ",omega_" << i;
    } 

    state_out_file << ",E\n";

   

    /*
    Create system 
    */
    std::unique_ptr<System<double>> system = make_system(config_system);

    /*
    Create state
    */
    State<double> x = (*system).initial_state(
        config_system, config.at("t_0").get<double>());

    /*
    Create integrator
    */
    std::unique_ptr<Integrator<double>> integrator = make_integrator(config);

    /*
    Create simulator
    */
    Simulator sim(*system, std::move(integrator), x);

    sim.run_sim(
        config.at("t_0").get<double>(),
        config.at("t_final").get<double>(),
        config.at("h").get<double>(),
        &state_out_file);

}