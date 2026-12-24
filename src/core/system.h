#pragma once

#include<Eigen/Dense>
#include<nlohmann/json.hpp>


#include "core/state.h"
#include "core/types.h"


/*
The system class describes the dynamics of a given system. It computes the time
derivative of a given state w.r.t the dynamics of a given system.
*/


template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;


template<typename T>
class System
{
protected:
    int n_; // Number of variables

public:
    System(int n)
        : n_(n)
        {}

    virtual ~System() = default;

    /*
    Computes time derivative 
    */
    virtual void time_derivative(
        double t,
        const VectorX<T>& x, 
        VectorX<T>* xdot
    ) const = 0;


    /*
    Initializes a state
    */
    virtual State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const = 0;
    
    virtual T compute_energy(const VectorX<T>& x) const
    {
        throw std::logic_error(
            "compute_energy not implemented for this system");
    }
    
};