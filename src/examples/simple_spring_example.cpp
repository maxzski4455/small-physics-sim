#include<iostream>
#include<iomanip>
#include<memory>

#include"simple_spring_system.h"
#include"state.h"
#include"simulator.h"
#include"Euler.h"



/*
This will be an executable that is used to test the simple spring simulation.
*/

int main(void)
{
    double x_0 = 1.0, v_0 = 0.0, k = 10.0 , m = 5.0, h;
    double t_0 = 0.0;
    double t_final = 10.0;

    // User inputs step size
    std::cout << "Enter step size: ";
    std::cin >> h;

    // Simple Spring System
    Simple_1D_Spring<double> sys(x_0, v_0, k, m);

    // State Vector
    State<double> x(1,1, t_0); // 1 object, 1 dimension, t=0

    // Populating State Vector
    /*
    It would be nice to have a cleaner way of doing this. 
    One possilbe way would be to have a state constructor that accepts a 
    system and then populates the state vector accordingly.
    */
    x.get_mutuable_state() << x_0, v_0; 
    
    Simulator<double> sim(sys, std::make_unique<Euler<double>>(), x);

    sim.run_sim(t_0, t_final, h);

    std::cout << std::right;
    std::cout << std::scientific << std::setprecision(10);

    std::cout << std::setw(20) << "Exact total energy";
    std::cout << std::setw(24) << "Simulated total energy";
    std::cout << std::setw(29) << "Absolute total energy error";

    std::cout << std::endl;

    std::cout << std::setw(20) << sys.exact_total_energy();
    std::cout << std::setw(24) << sys.compute_total_energy(sim.get_state());
    std::cout << std::setw(29) << sys.total_energy_error(sim.get_state());

    std::cout << std::endl;



    // Lets see what happens when we use the Euler integrator.


    return 0;
}