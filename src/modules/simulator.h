#pragma once


#include"state.h"
#include"system.h"
#include"test_system.h"
#include"integrator.h"
#include"Euler.h"
#include"types.h"


#include<Eigen/Dense>
/*
The simulator actually carrying out the simulation. 
*/


template<typename T>
class Simulator
{
    private:
        int step_count_ = 0;
        double t_0_;
        double h_;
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
            State<T> state,
            double t_0,
            double h
        )
            : sys_(sys),
            integrator_(std::move(integrator)),
            state_(std::move(state)),
            t_0_(t_0),
            h_(h)
        {}

        virtual void run_sim(double t_final)
        {
            while(state_.get_time() + h_ <= t_final)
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