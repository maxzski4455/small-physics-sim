#pragma once

#include<Eigen/Dense>
#include<nlohmann/json.hpp>


#include "state.h"
#include "types.h"


/*
System is a class that stores keeps track of what objects are in a 
system.
*/


template<typename T>
using VectorX = Eigen::Matrix<T, Eigen::Dynamic, 1>;


template<typename T>
class System
{
protected:
    int n_; // Number of objects
    int d_; // Number of dimensions
/*
Each system will need to keep track of it's objects and what type of 
forces are applied to it. 
*/
public:
    System(int n, int d)
        : n_(n),
        d_(d)
        {}
    virtual ~System() = default;

    virtual void time_derivative(
        double t,
        const VectorX<T>& x, 
        VectorX<T>* xdot
    ) const = 0;


    virtual State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const = 0;
    
    virtual T compute_energy(const VectorX<T>& x) const
    {
        throw std::logic_error(
            "compute_energy not implemented for this system");
    }
    
};