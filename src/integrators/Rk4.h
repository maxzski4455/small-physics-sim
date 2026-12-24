#pragma once

#include <Eigen/Dense>
#include "core/integrator.h"
#include "core/system.h"


/*
Classic 4th-order Runge-Kutta:
    k1 = f(t,       x)
    k2 = f(t + h/2, x + h/2 * k1)
    k3 = f(t + h/2, x + h/2 * k2)
    k4 = f(t + h,   x + h   * k3)
    x_{n+1} = x_n + h/6 * (k1 + 2k2 + 2k3 + k4)
Error is O(h^4). Works for any state layout.
*/

template<typename T>
class Rk4 final : public Integrator<T>
{
private:
    VectorX<T> k1_, k2_, k3_, k4_, tmp_;

    void resize_buffers(Eigen::Index n)
    {
        k1_.resize(n);
        k2_.resize(n);
        k3_.resize(n);
        k4_.resize(n);
        tmp_.resize(n);
    }

public:
    void step(
        const System<T>& sys,
        double t,
        double h,
        VectorX<T>* x
    ) override
    {
        if (k1_.size() != x->size())
        {
            resize_buffers(x->size());
        }

        sys.time_derivative(t, *x, &k1_);

        tmp_ = *x + (0.5 * h) * k1_;
        sys.time_derivative(t + 0.5 * h, tmp_, &k2_);

        tmp_ = *x + (0.5 * h) * k2_;
        sys.time_derivative(t + 0.5 * h, tmp_, &k3_);

        tmp_ = *x + h * k3_;
        sys.time_derivative(t + h, tmp_, &k4_);

        *x += (h / 6.0) * (k1_ + 2.0 * k2_ + 2.0 * k3_ + k4_);
    }
};