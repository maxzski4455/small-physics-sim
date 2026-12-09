#pragma once


#include"state.h"
#include"system.h"
#include"test_system.h"
#include"integrator.h"
#include"Euler.h"
#include"simulator.h"


#include<Eigen/Dense>


template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;

template<typename T>
Simulator::run
