#pragma once

#include"simulator.h"

/*
Test an exact solution with the simulated one
*/

template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
class Convergence_Tester : Final Simulator
{
    private:
        VectorX analytical_solution_;
        VectorX error_vector_;

};