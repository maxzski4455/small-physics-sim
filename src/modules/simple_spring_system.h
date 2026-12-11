#pragma once

#include<cmath>
#include<Eigen/Dense>

#include"types.h"
#include"system.h"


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
    /*
    Maybe instead of having so many memeber variables I should instead just
    save the initial quantities somewhere once. 
    */
    T x_0_;
    T v_0_;
    T k_;
    T m_;
    T omega_;
    T A_;
    T phi_;
    T K_;
    T U_;
    T T_;

public:
    Simple_1D_Spring(T x_0, T v_0, T k, T m)
        : System<T>(1,1) // 1 object and 1 dimension
        , x_0_(x_0)
        , v_0_(v_0)
        , k_(k)
        , m_(m)
        {
            omega_ = std::sqrt(k_/m_);
            A_ = std::sqrt(x_0*x_0 + (v_0/omega_)*(v_0/omega_));
            phi_ = std::atan2(-v_0/omega_, x_0);
            K_ = static_cast<T>(0.5) * m_ * v_0_ * v_0_;
            U_ = static_cast<T>(0.5) * k_ * x_0_*x_0_;
            T_ = K_ + U_;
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
};
