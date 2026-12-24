#pragma once

#include<Eigen/Dense>

#include "core/system.h"
#include "core/state.h"

template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Test_System final : public System<T>
{
    private:
        double g_ = -9.81;
    public:
        Test_System(int n, int d, double g = -9.81):
            System<T>(n, d),
            g_(g)
            {
            }
        /*
        xdot = <qdot, vdot>^T
        */
        void time_derivative(
            double t,
            const  VectorX<T>& x, 
            VectorX<T>* xdot
        ) const override
        {
            const int nd = this->n_ * this->d_;
            
            xdot->head(nd) = x.tail(nd); // qdot
            xdot->tail(nd).setZero(); // vdot
            xdot->tail(this->n_).setConstant(g_); // vdot
        }
};