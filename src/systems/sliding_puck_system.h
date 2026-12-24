#pragma once

#include<nlohmann/json.hpp>

#include<Eigen/Dense>
#include "core/system.h"
#include "core/state.h"
#include "core/types.h"


/*
Simulates a puck moving in a straight line at constant velocity on a surface 
that is being rotated at a constant speed in R2. Currently only works for one 
object starting at the origin.


Will need to implement a function that uses a transformation matrix.
After applying this transformation matrix we should see the puck move in a 
straight line.
*/

template<typename T>
class Sliding_Puck_System final : public System<T>
{
private:
    double omega_; // Angular velocity 

public:
    Sliding_Puck_System(const nlohmann::json& system_config)
        :   System<T>(1), // 1 variable 
            omega_(system_config.at("omega").get<double>())
    {
    }
    
    State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const override
    {
        nlohmann::json state_variables = system_config.at("state");

        /*
        Initial state in 2D. Currently only works at the origin.
        */
        double x_0 = state_variables.at("x_0").get<double>();
        double y_0 = state_variables.at("y_0").get<double>();
        double xdot = state_variables.at("xdot_0").get<double>();
        double ydot = state_variables.at("ydot_0").get<double>();

        
        State<T> x(2, t_0); // 1 variable

        /*
        Populate the state  
        */
        x.get_mutable_state()[0] = x_0;
        x.get_mutable_state()[1] = y_0;
        x.get_mutable_state()[2] = xdot;
        x.get_mutable_state()[3] = ydot;
        
        return x;
    }

    /*
    Derivative 
    */
    void time_derivative(
        double t,
        const VectorX<T>& x,
        VectorX<T>* xdot) const override
    {
        /*
        Velocity 
        */
        (*xdot).head(2) = x.tail(2);


        /*
        Acceleration 
        */
        (*xdot)[2] =    2 * this->omega_ * (*xdot)[1]
                        + this->omega_*this->omega_ * x[0];

        (*xdot)[3] =    -2 * this->omega_ * (*xdot)[0]
                        + this->omega_*this->omega_ * x[1];      
    }


    /*
    Function for computing the energy. 
    */
    T compute_energy(const VectorX<T>& x) const override
    {
        /*
        Puck is massless so there is no energy
        */
        return 0;
    }
};
