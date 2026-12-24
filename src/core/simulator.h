#pragma once

#include<memory>
#include<fstream>


#include "core/state.h"
#include "core/system.h"
#include "core/integrator.h"
#include "core/types.h"

#include<cmath>

#include<Eigen/Dense>
/*
The simulator actually carrying out the simulation. 
*/
class Simulator
{
private:
    long long number_of_steps_ = 0;
    long long step_count_ = 0;
    double t_0_ = 0.0;
    double t_final_ = 0.0;
    double h_ = 0.0;
    const System<double>& sys_;
    std::unique_ptr<Integrator<double>> integrator_;
    State<double> state_;
/*
Each simulator needs a system to simulate and a integrator to carry out
the simulation. 
*/
public:
    Simulator(
        const System<double>& sys,
        std::unique_ptr<Integrator<double>> integrator,
        State<double> state
    ): 
        sys_(sys),
        integrator_(std::move(integrator)),
        state_(std::move(state))
    {
    }

    /*
    Runs a simulation
    */
    void run_sim(double t_0, double t_final, double h);
    
    /*
    Runs a simulation and writes the state values at every step to a csv file.
    */
    void run_sim(
        double t_0, 
        double t_final, 
        double h, 
        std::ofstream* state_file);

    VectorX<double>& get_state()
    {
        return state_.get_mutable_state();
    }

    int get_step_count()
    {
        return step_count_;
    }

    double get_time()
    {
        return state_.get_time();
    }
};