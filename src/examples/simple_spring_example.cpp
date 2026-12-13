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
    Writing results to a file 
    */
    
    std::ofstream state_out_file;
    
    


    // double x_0 = 1.0, v_0 = 0.0, k = 10.0 , m = 5.0, h;
    // double t_0 = 0.0;
    // double t_final = 10.0;

    // User inputs step size
    // std::cout << "Enter step size: ";
    // std::cin >> h;

    // Simple Spring System
    Simple_1D_Spring<double> sys(
        config_system["x_0"],
        config_system["v_0"],
        config_system["k"],
        config_system["m"]
    );

    // State Vector
    State<double> x(1, 1, config.at("t_0")); // 1 object, 1 dimension, t=0

    // Populating State Vector
    /*
    It would be nice to have a cleaner way of doing this. 
    One possilbe way would be to have a state constructor that accepts a 
    system and then populates the state vector accordingly.
    */
    x.get_mutuable_state() << config_system["x_0"], config_system["v_0"];

    // Integrator
    std::unique_ptr<Integrator<double>> integrator;
    /*
    We need a function that handles what integrator to assign given a string. 
    */
    if(config["integrator"] == "Euler")
    {
        integrator = std::make_unique<Euler<double>>();
    }
    
    // Simulator
    Simulator<double> sim(sys, std::move(integrator), x);

    /*
    Handling where the run info will be stored after the sim is complete. 
    For each run a directory will be created thatstores the simulated data and 
    it's associated config file.
    */
    // Gets directory name
    std::filesystem::path output_sim_dir = (
        config["output_directory"].get<std::string>());
    // Creates directory
    std::filesystem::create_directories(output_sim_dir);
    // Copys the config and puts it in the new directory
    std::filesystem::copy_file(argv[1], output_sim_dir / "config.json");
    //^^^^^^^^^^Overwriting operation may be unnecassary^^^^^^^^^^^^^^^^
    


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


    // std::cout << std::right;
    // std::cout << std::scientific << std::setprecision(10);

    // std::cout << std::setw(20) << "Exact total energy";
    // std::cout << std::setw(24) << "Simulated total energy";
    // std::cout << std::setw(29) << "Absolute total energy error";

    // std::cout << std::endl;

    // std::cout << std::setw(20) << sys.exact_total_energy();
    // std::cout << std::setw(24) << sys.compute_total_energy(sim.get_state());
    // std::cout << std::setw(29) << sys.total_energy_error(sim.get_state());

    // std::cout << std::endl;

    return 0;
}