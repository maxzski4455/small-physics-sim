#pragma once

#include<Eigen/Dense>

/*
Anything that is in the state can be subject to forces
*/
template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T> 
class State
{

    private:
        /*
        We expect all state vectors to of the form <q,v>^T where q is the
        positional segment and v is the velocity segment.
        t_ is time.
        n_ is the number of objects in this state.
        */
        VectorX<T> x_; 
        double t_ = 0;
        int n_;
        int d_;


    public:
        /*
        The argument n represents the number of objects
        we want to keep track of. 
        The argument d is the number of dimensions that the state has.
        */
        State(int n, int d, double t_0)
            : x_(2 * n * d),
            n_(n),
            d_(d),
            t_(t_0)
        {
        }
        double get_time()
        {
            return t_;
        }

        void set_time(double t)
        {
            t_=t;
        }


        VectorX<T>* get_state_pointer()
        {
            return &x_;
        }

        VectorX<T>& get_mutuable_state()
        {
            return x_;
        }

        /*
        We need a way to construct the initial values for the states. 
        When should this be done?
        */
};