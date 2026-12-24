#include<Eigen/Dense>
#include <stdexcept>
#include<fstream>

#include "core/state.h"
#include "core/system.h"
#include "systems/test_system.h"
#include "core/integrator.h"
#include "integrators/Euler.h"
#include "core/simulator.h"
/*
Runs a simulation
*/
void Simulator::run_sim(double t_0, double t_final, double h)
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
void Simulator::run_sim(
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

    /*
        If I ever want to write a different system to a csv i'll need a way to
        write it without accessing the state using it's indices. I feel like I might
        be able to just use Eigen to do this. I will always want to record the time
        and then the whole state.
    */
    // Formatting
    const Eigen::IOFormat csv_row(
        Eigen::FullPrecision,
        Eigen::DontAlignCols, ",", ",");

    // Function to write the state at a given time.
    auto write_row = [&]() {
    *state_file << state_.get_time() << ','
                << this->get_state().transpose().format(csv_row) << ','
                << this->sys_.compute_energy(this->get_state()) 
                << '\n';
    };

    // Initial Row
    write_row();

    for(long long k = 0; k < number_of_steps_; k++)
    {
        integrator_->step(sys_, state_.get_time(), h_, state_.get_state_pointer());
        ++step_count_;

        state_.set_time(t_0_ + h_ * step_count_); 
        write_row();
    }
}

