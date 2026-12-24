#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <memory>
#include <nlohmann/json.hpp>

#include "integrators/Rk4.h"
#include "systems/pendulum_system.h"
#include "systems/simple_spring_system.h"
#include "core/simulator.h"

// Error in x after running the spring to t = 10
double spring_error(double h)
{
    /*
    Config used for testing 
    */
    nlohmann::json config = {
        {
            "state", {
            {"x_0", 1.0},
            {"v_0", 0.0}
            }
        },
        {"k", 10.0},
        {"m", 5.0}
    };

    /*
    Creates system 
    */
    Simple_1D_Spring<double> spring(config);

    /*
    Creates integrator and simulation 
    */
    Simulator sim(
        spring,
        std::make_unique<Rk4<double>>(),
        spring.initial_state(config, 0.0));

    /*
    Run simulaiton
    */
    sim.run_sim(0.0, 10.0, h);

    /*
    Exact position at final time
    */
    double exact = std::cos(std::sqrt(10.0 / 5.0) * 10.0);

    /*
    Compares final position on the sim with the exact solution
    */
    return std::abs(sim.get_state()(0) - exact);
}

TEST_CASE("Spring matches its exact solution")
{
    REQUIRE(spring_error(1e-3) < 1e-9);
}

TEST_CASE("RK4 is fourth order")
{
    /*
    Starting step size 
    */
    double h = 0.1;

    /*
    Number of times to half
    */
    int k = 5;

    /*
    Ratio 
    */
    double ratio = 0;

    for(int i = 1; i <= k; i++)
    {
        /*
        Compute ratio 
        */
        ratio = spring_error(h) / spring_error(h / 2);

        /*
        Halve step size 
        */
        h = h / 2;
        
        CAPTURE(h, ratio);
        CHECK(ratio > 14.0);   // halving h should cut error ~16x
        CHECK(ratio < 18.0);
    }
}


TEST_CASE("Pendulum conserves energy with RK4")
{
    /*
    I should consider adding a get max error function to get the maximum
    error in the energy throughout the entire simulation. 
    */


    /*
    Starting step size 
    */
    double h = 0.01;

    /*
    Number of times to half
    */
    int k = 1;

    nlohmann::json config = {
        {"g", 9.81},
        {"n_rods", 2},
        {
            "state", {
                {"thetas_0", {1.0, 0.5}},
                {"omegas_0", {0.0, 0.0}},
                {"masses", {1.0, 1.0}},
                {"lengths", {1.0, 1.0}}
            }
        }
    };

    Pendulum_System<double> pendulum(config);

    for(int i = 1; i <= k; i++)
    {

        Simulator sim(pendulum, std::make_unique<Rk4<double>>(),
                  pendulum.initial_state(config, 0.0));

        /*
        Initial Energy
        */
        double E_0 = pendulum.compute_energy(sim.get_state());

        sim.run_sim(0.0, 5.0, h);

        double E = pendulum.compute_energy(sim.get_state());
        double error = std::abs(E - E_0);

        CAPTURE(h, error);
        CHECK(error < 1e-3);
        /*
        Halve step size 
        */
        h = h / 2;
    }
}