#pragma once

#include "core/system.h"
#include<Eigen/Dense>
/*
Class used to swap out integrators
*/


template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Integrator
{
    public:
        virtual ~Integrator() = default;
        virtual void step(
            const System<T>& sys,
            double t,
            double h,
            VectorX<T>* x
        ) = 0;
};