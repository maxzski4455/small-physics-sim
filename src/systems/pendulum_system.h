#pragma once

#include<cmath>
#include<Eigen/Dense>
#include<nlohmann/json.hpp>
#include<vector>
#include<stdexcept>


#include "core/system.h"
#include "core/state.h"
#include "core/types.h"
/*
System simulating the dynamics of a double pendulum. We assume we have two rods
with point masses on the end of each rod. One of the rods is fixed on the end
without the point mass and the other rod is fixed to the end of the first rod.

We have the following quantities

    - Kinematics
    theta_i ~ angle of the ith rod w.r.t the vertical axis
    m_i ~ point mass of the ith rod 
    L_i ~ length of the ith rod 
    omega_i ~ angular velocity of the ith rod 
    g ~ gravity 
    delta ~ difference between thetas 

    - Matrices and Vectors (all vectors are columns)
    q ~ theta vector = <theta_1, theta_2>
    omega ~ angular velocity vector = <omega_1, omega_2>
    x ~ state vector = <q, omega>
    M ~ Mass matrix
    f ~ force  vector


We will update the rods state by solving a linear system of equations

[M(q)][q''] = [f(q, q')] 

where M(q) is a mass matrix and [q''] is the acceleration column
vector and [f(q,q')] is the force column vector. This is F=ma.

For two rods the matrix [M(q)] has the form:

    [   [(m1+m2)*L1     , m2*L2*cos(delta)],
        [L1*cos(delta)  ,               L2]     ]

and for [f(q,q')] has the form

    [   [   -m2*L2*omega2^2*sin(delta) - (m1+m2)*g*sin(theta1)  ],
        [   L1*omega1^2*sin(delta)  - g*sin(theta2)             ]   ].


I will use eigens solver to solve this linear system of equations.
After solving the system of equations we can pass [q''] to our integrator to
integrate our entire state x.
*/


template<typename T>
class Pendulum_System final : public System<T>
{
private:
    double g_;
    std::vector<double> masses_;
    std::vector<double> lengths_;
    std::vector<double> cumulative_masses_; // Cummulative mass of the 
                                             // system at the ith rod.

public:
    Pendulum_System(const nlohmann::json& system_config)
        :   System<T>(system_config.at("n_rods").get<int>()), 
            g_(system_config.at("g").get<double>()),
            masses_(
                system_config
                .at("state")
                .at("masses")
                .get<std::vector<double>>()),
            lengths_(
                system_config
                .at("state")
                .at("lengths")
                .get<std::vector<double>>())
    {
        const int n = system_config.at("n_rods").get<int>();
        /*
        Check sizes 
        */
        if (
            static_cast<int>(masses_.size()) != n ||
            static_cast<int>(lengths_.size()) != n)
            {
                throw std::invalid_argument(
                    "masses/lengths cumulative_massess have n_rods entries");
            }
        double cum_sum = 0.0;
        cumulative_masses_.resize(n);
        
        /*
        Cumulative masses of the system at the ith rod
        */
        for(int i = n - 1; i >= 0; i--)
        {
            cum_sum += masses_[i];
            cumulative_masses_[i] = cum_sum;
        }

    }

    State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const override
    {
        nlohmann::json system_quantities = system_config.at("state");

        auto thetas =   system_quantities
                        .at("thetas_0").get<std::vector<double>>();
        auto omegas =   system_quantities
                        .at("omegas_0").get<std::vector<double>>();
        int n = system_config.at("n_rods").get<int>(); // Number of variables

        if (thetas.size() != n || omegas.size() != n)
        {
            throw std::invalid_argument(
                "thetas_0/omegas_0 must have n_rods entries");
        }

        /*
        Initialize the state
        */
        State<T> x(n, t_0);
        
        for(int i = 0; i < n; i++)
        {
            x.get_mutable_state()[i] = thetas[i];
            x.get_mutable_state()[n + i] = omegas[i];
        }
        return x;
    }

    /*
    Function that builds the mass matrix 
    */
    Eigen::MatrixXd build_mass_matrix(const VectorX<T>& x) const
    {
       // Number of rods
        const int n = x.size() / 2;

        // Thetas
        const VectorX<T> thetas = x.head(n); 

        // Mass matrix
        Eigen::MatrixXd M = Eigen::MatrixXd::Zero(n,n);
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                
                M(i,j) =    this->cumulative_masses_[std::max(i,j)] *
                            this->lengths_[i] * 
                            this->lengths_[j] *
                            std::cos(thetas[i] - thetas[j]);

            }
        }
        return M;
    };

    /*
    Function that builds the force vector 
    */
    VectorX<T> build_force_vector(const VectorX<T>& x) const
    {
        // Number of rods
        const int n = x.size() / 2;

        // Thetas
        const VectorX<T> thetas = x.head(n); 

        // Omegas
        const VectorX<T> omegas = x.tail(n);

        // Force Vector
        VectorX<T> f = VectorX<T>::Zero(n);
        for(int i = 0; i < n; i++)
        {
            f(i) =  -1 * this->cumulative_masses_[i] *
                    this->g_ *
                    this->lengths_[i] *
                    std::sin(thetas[i]);

            for(int j = 0; j < n; j++)
            {
                
                f(i) -= this->cumulative_masses_[std::max(i,j)] * 
                        this->lengths_[i] *
                        this->lengths_[j] *
                        std::sin(thetas[i] - thetas[j]) *
                        omegas[j]*omegas[j];
            }
        }
        return f;
    }


    /*
    Derivative 
    */
    void time_derivative(
        double t,
        const VectorX<T>& x,
        VectorX<T>* xdot) const override
    {
        // Number of rods
        const int n = x.size() / 2;

        Eigen::MatrixXd M = build_mass_matrix(x);

        VectorX<T> f = build_force_vector(x);

        /*
        Now that we have the force vector and mass matrix we can 
        solve for [q'']. Our mass matrix should always be square and invertible
        so we can use ldlt() to solve for [q''].
        */
        VectorX<T> qddot = M.ldlt().solve(f);

        /*
        Assign values to xdot = <omegas, q''> 
        */
        (*xdot).head(n) = x.tail(n);
        (*xdot).tail(n) = qddot;
    }


    /*
    Function for computing the energy. 
    */
    T compute_energy(const VectorX<T>& x) const override
    {
        // Number of rods
        const int n = x.size() / 2;

        // Thetas
        const VectorX<T> thetas = x.head(n); 

        // Omegas
        const VectorX<T> omegas = x.tail(n);

        // Energy
        T kinetic = 0.0, potential = 0.0;

        for (int i = 0; i < n; i++) {
            potential -=    cumulative_masses_[i] *
                            g_ *
                            lengths_[i] *
                            std::cos(thetas[i]);
            for (int j = 0; j < n; j++)
                kinetic +=  0.5 * cumulative_masses_[std::max(i, j)] *
                            lengths_[i]*lengths_[j] *
                            std::cos(thetas[i] - thetas[j]) *
                            omegas[i]*omegas[j];
        }
        return kinetic + potential;
    }
};

