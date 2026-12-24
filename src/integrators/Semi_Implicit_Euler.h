#pragma once

#include<Eigen/Dense>

#include "core/integrator.h"
#include "core/system.h"


/*
Class to preform semi implicit Euler integration
*/
template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Semi_Implicit_Euler final : public Integrator<T>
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
        const Eigen::Index half_split = x->size() / 2;
        sys.time_derivative(t, *x, &xdot_);
        x->tail(half_split) +=  h * xdot_.tail(half_split);
        x->head(half_split) +=  h * x->tail(half_split);
    }
};
