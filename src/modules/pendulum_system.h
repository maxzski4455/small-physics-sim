#pragma once

#include<cmath>
#include<Eigen/Dense>
#include<nlohmann/json.hpp>
#include<vector>
#include<stdexcept>


#include"system.h"
#include"state.h"
#include"types.h"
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
    delta ~ difference between thetas = theta_1 - theta_2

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


I will use eigens solver to solve the linear system of equations.
After solving the system of equations we will have [q'']. Notice that 

x' = <q', omega'> = <omega, q''>

so by solving for [q''] we have solved x'. Therefore the linear algebra solver
will live in the derivative function of the system.
*/


template<typename T>
class Pendulum_System final : public System<T>
{
private:
    double g_;
    std::vector<double> masses_;
    std::vector<double> lengths_;
    std::vector<double> cummulative_masses_; // Cummulative mass of the 
                                             // system at the ith rod.

public:
    Pendulum_System(const nlohmann::json& system_config)
        :   System<T>(system_config.at("n_rods").get<int>(), 2), 
            g_(system_config.at("g").get<double>()),
            masses_(system_config.at("masses").get<std::vector<double>>()),
            lengths_(system_config.at("lengths").get<std::vector<double>>())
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
                    "masses/lengths cummulative_massesst have n_rods entries");
            }
        double cum_sum = 0.0;
        cummulative_masses_.resize(n);
        
        /*
        Cumcummulative_masseslative sum of the system at the ith rod
        */
        for(int i = n - 1; i >= 0; i--)
        {
            cum_sum += masses_[i];
            cummulative_masses_[i] = cum_sum;
        }

    }

    State<T> initial_state(
        const nlohmann::json& system_config,
        double t_0) const override
    {
        auto thetas = system_config.at("thetas_0").get<std::vector<double>>();
        auto omegas = system_config.at("omegas_0").get<std::vector<double>>();
        int n = system_config.at("n_rods").get<int>();

        if (thetas.size() != n || omegas.size() != n)
        {
            throw std::invalid_argument(
                "thetas_0/omegas_0 must have n_rods entries");
        }

        /*
        Each rod only has 2 quantities we care about. 
        */
        State<T> x(n, 2, t_0);

        VectorX<T>& x_ref = x.get_mutuable_state();
        
        for(int i = 0; i < n; i++)
        {
            x_ref[i] = thetas[i];
            x_ref[n + i] = omegas[i];
        }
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
        // Number of rods
        const int n = x.size() / 2;

        // Thetas
        const VectorX<T> thetas = x.head(n); 

        // Omegas
        const VectorX<T> omegas = x.tail(n);

        // Mass matrix
        Eigen::MatrixXd M = Eigen::MatrixXd::Zero(n,n);
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                double cummulative_mass = 0.0;
                for(int k = j; k <= n; k++)
                {
                    cummulative_mass += this->masses_[k];
                }
                M(i,j) =    this->cummulative_masses_[j] *
                            this->lengths_[i] * 
                            this->lengths_[j] *
                            std::cos(thetas[i] - thetas[j]);

            }
        }

        // Force Vector
        VectorX<T> f = VectorX<T>::Zero(n);
        
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                for(int k = i; k < n; k++)
                {
                    f(i) += this->cummulative_masses_[k];
                }
                f(i) *= this->lengths_[i] *
                this->lengths_[j] *
                std::sin(thetas[i] - thetas[j]) *
                thetas[j]*thetas[j];
            }

            f(i) +=  this->g_ *
                    std::sin(thetas[i]) *
                    this->cummulative_masses_[i];
        }


        /*
        Now that we have the force vector and mass matrix we can 
        solve for [q'']. Our mass matrix should always be square and invertible
        so we can use partialPivLu() to solve for [q''].
        */
        VectorX<T> qddot = M.partialPivLu().solve(f);

        /*
        Assign values to xdot = <omegas, q''> 
        */
        (*xdot).head(n) = x.tail(n);
        (*xdot).tail(n) = qddot;
    }

};

