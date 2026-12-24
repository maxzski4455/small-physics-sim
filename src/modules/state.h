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
        In general we our state vector will keep track of a set of n variables 
        their derivatives. Our state vector will have a size of 2n.
        n_ is the number of variables in the state.
        */
        VectorX<T> x_; 
        double t_ = 0;
        int n_;


    public:
        /*
        The argument n represents the number of objects
        we want to keep track of. 
        The argument d is the number of dimensions that the state has.
        */
        State(int n, double t_0)
            : x_(2 * n),
            n_(n),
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

        VectorX<T>& get_mutable_state()
        {
            return x_;
        }
};