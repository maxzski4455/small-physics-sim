#pragma once

#include<Eigen/Dense>
#include <stdexcept>
#include<fstream>

#include"types.h"
#include"state.h"
#include"system.h"
#include"test_system.h"
#include"integrator.h"
#include"Euler.h"
#include"simulator.h"
/*
Runs a simulation
*/
template<typename T>
void Simulator<T>::run_sim(double t_0, double t_final, double h)
{
    this->t_0_ = t_0;
    this->t_final_ = t_final;
    this->h_ = h;
    /*
        To prevent rounding errors we calculate the number of steps
        needed and use a for loop. Before I was using a while loop
        where we added h_ to the current time each step.
        I need to take care of cases where there is a partial step.
    */
    number_of_steps_ = std::llround(t_final_ / h);
        
    for(long long k = 0; k < number_of_steps_; k++)
    {
        integrator_->step(sys_, state_.get_time(), h_, state_.get_state_pointer());
        ++step_count_;
        state_.set_time(t_0_ + h_ * step_count_); 

    }
}
    
/*
Runs a simulation and writes the state values at every step to a csv file.
*/
template<typename T>
void Simulator<T>::run_sim(
    double t_0, 
    double t_final, 
    double h, 
    std::ofstream* state_file
)
{

    if(!state_file->is_open())
    {
        throw std::runtime_error("File is not opened.");
    }
    // Number of digits after decimal
    *state_file << std::setprecision(17);

    this->t_0_ = t_0;
    this->t_final_ = t_final;
    this->h_ = h;
    /*
        To prevent rounding errors we calculate the number of steps
        needed and use a for loop. Before I was using a while loop
        where we added h_ to the current time each step.
        I need to take care of cases where there is a partial step.
    */
    number_of_steps_ = std::llround(t_final_ / h);

    // Initial row.
    *state_file << state_.get_time() << ',' << this->get_state()(0); 
    *state_file << ',' << this->get_state()(1) << '\n';

    for(long long k = 0; k < number_of_steps_; k++)
    {
        integrator_->step(sys_, state_.get_time(), h_, state_.get_state_pointer());
        ++step_count_;

        state_.set_time(t_0_ + h_ * step_count_); 

        *state_file << state_.get_time() << ',' << this->get_state()(0); 
        *state_file << ',' << this->get_state()(1) << '\n';
    }
}

