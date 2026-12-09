#pragma once

#include"simulator.h"
#include<Eigen/Dense>

/*
Test an exact solution with the simulated one
*/

template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Test_Simulator final : private Simulator
{
    private:    
        VectorX<T> analytical_solution_;
        VectorX<T> error_vector_;

    public:
        Test_Simulator(
            VectorX<T> analytical_solution
        ):
            analytical_solution_(analytical_solution),
        {
            (error_vector_.resize(analytical_solution_.size())).setZero();
        }
};