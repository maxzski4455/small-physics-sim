#pragma once


#include"state.h"
#include"system.h"
#include"test_system.h"
#include"integrator.h"
#include"Euler.h"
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

        virtual void run_sim(double t_0, double t_final, double h)
        {
			t_0_ = t_0;
			t_final_ = t_final;
			h_ = h;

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
