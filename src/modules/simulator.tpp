#pragma once

#include<Eigen/Dense>

#include"types.h"
#include"state.h"
#include"system.h"
#include"test_system.h"
#include"integrator.h"
#include"Euler.h"
#include"simulator.h"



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