#pragma once

#include<cmath>
#include<Eigen/Dense>
#include<nlohmann/json.hpp>

#include"types.h"
#include"system.h"
#include"state.h"


/*
    A simple spring system that oscilates on a single axis with a exact solution
    of x(t) = A*cos(omega*t + phi). The quantities of interest are below.

    - Kinamatics
    x     ~ Displacement
    v     ~ Velocity = -A*omega*sin(omega*t + phi)
    a     ~ Acceleration = -A*omega^2*cos(omega*t + phi)
    m     ~ Mass
    t     ~ Time
    k     ~ Spring constant
    omega ~ Angular frequency = (sqrt(k/m))
    A     ~ Amplitude = sqrt(x_0^2 + (v_0/omega)^2)
    phi   ~ Phase = atan2(-v_0/omega, x_0)

    - Energy
    K ~ Kinetic Energy = (1/2)*m*v^2
    U ~ Potential Energy = (1/2)*k*x^2
    T ~ Total Energy = K + U = (1/2)*k*A^2 

    The state of this system will look like <x(t), v(t)>^T. 
    The derivative of the system will be <v(t), a(t)>^T.

    For constructing the system we will need to provide the following
    - Quantities for the Constructor
    x_0
    v_0
    k
    m

    We use the given quantities to compute the others.
    For now we will have the following assumptions
    - Assumptions
    t_0 = 0
    Frictionless
    No air resitance
*/


template<typename T>
class Simple_1D_Spring final : public System<T>
{
private:
    T x_0_;
    T v_0_;
    T k_;
    T m_;

public:
    Simple_1D_Spring(T x_0, T v_0, T k, T m)
        : System<T>(1,1) // 1 object and 1 dimension
        , x_0_(x_0)
        , v_0_(v_0)
        , k_(k)
        , m_(m)
        {
        }
    Simple_1D_Spring(const nlohmann::json& system_config)
        : System<T>(1,1) // 1 object and 1 dimension
        , x_0_(system_config.at("x_0"))
        , v_0_(system_config.at("v_0"))
        , k_(system_config.at("k"))
        , m_(system_config.at("m"))
        {
        }
    
    void time_derivative(
        double t,
        const VectorX<T>& x,
        VectorX<T>* xdot) const override
    {
        /*
        We only have 1 object and 1 dimension so the positional quantitiy
        should be in the first index and the velocity quantity should be in the
        second index.
        */
        (*xdot)(0) = x(1);
        (*xdot)(1) = -1 * (k_/m_) * x(0);
    }
    
    /*
    Returns the initial state of a simple spring 
    */
    State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const override
    {
        State<T> x(1, 1, t_0);
        x.get_mutuable_state() <<   system_config.at("x_0").get<double>(),
                                    system_config.at("v_0").get<double>();
        return x;
    }

    /*
    A function that returns the approximated kenetic energy of the system 
    */
    T compute_kinetic_energy(const VectorX<T>& x) const
    {
            return 0.5 * (m_ * x(1)*x(1));
    }

    /*
    A function that returns the approximated kenetic energy of the system 
    */
    T compute_potential_energy(const VectorX<T>& x) const
    {
            return 0.5 * (k_ * x(0)*x(0));
    }

    /*
    A function that returns the approximated total energy of the system at a 
    given time. 
    */
    T compute_total_energy(const VectorX<T>& x) const
    {
        return compute_kinetic_energy(x) + compute_potential_energy(x);
    }

    /*
    A function that returns the exact total energy of the system. 
    */
    T exact_total_energy() const
    {
        return (
            0.5 * k_ * (x_0_*x_0_ + v_0_*v_0_* m_ / k_)
        );
    }

    /*
    A function that returns the absolute error in the energy approximation 
    */
    T total_energy_error(const VectorX<T>& x) const
    {
        return std::abs(exact_total_energy() - compute_total_energy(x));
    }
};
