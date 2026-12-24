#pragma once

#include<Eigen/Dense>
#include "core/integrator.h"
#include "core/system.h"
#include "core/state.h"

/*
Class to preform Euler integration
*/
template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Euler final : public Integrator<T>
{
    private:
        VectorX<T> xdot_;
    public:
        void step(
            const System<T>& sys,
            double t,
            double h,
            VectorX<T>* x 
        ) override
        {
            if (xdot_.size() != x->size()) 
            {
                xdot_.resize(x->size());
            }
            sys.time_derivative(t, *x, &xdot_);
            *x +=  h * (xdot_);
        }
};

