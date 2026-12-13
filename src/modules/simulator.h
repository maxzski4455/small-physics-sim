#pragma once

#include<memory>
#include<fstream>


#include"state.h"
#include"system.h"
#include"integrator.h"
#include"types.h"

#include<cmath>

#include<Eigen/Dense>
/*
The simulator actually carrying out the simulation. 
*/


template<typename T>
class Simulator
{
private:
    long long number_of_steps_ = 0;
    long long step_count_ = 0;
    double t_0_ = 0.0;
    double t_final_ = 0.0;
    double h_ = 0.0;
    const System<T>& sys_;
    std::unique_ptr<Integrator<T>> integrator_;
    State<T> state_;
/*
Each simulator needs a system to simulate and a integrator to carry out
the simulation. 
*/
public:
    Simulator(
        const System<T>& sys,
        std::unique_ptr<Integrator<T>> integrator,
        State<T> state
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

    VectorX<T>& get_state()
    {
        return state_.get_mutuable_state();
    }

    int get_step_count()
    {
        return step_count_;
    }

    double get_time()
    {
        return state_.get_time();
    }

    /*
    Resets the simulation object. There is probably a better way to do this.
    Doesn't currently work. The simulation object has a System object that is
    constant. We can not reassign it a new System object?
    */
    void reset_sim(
        const System<T>& sys,
        std::unique_ptr<Integrator<T>> integrator,
        State<T> state,
        double t_0,
        double h
    )
    {
        sys_ = sys;
        integrator_ = std::move(integrator);
        state_ = std::move(state);
        t_0_ = t_0;
        h_ = h;
    }
};



#include<simulator.tpp>