"""
Plots the final positinal errors from spring simulations 
ran by different integrators.
"""
from pathlib import Path
import json
import numpy as np
import matplotlib.pyplot as plt

PROJECT_DIRECTORY = Path(__file__).resolve().parent.parent

def generate_plot(results_directory : Path):

    OUTPUT_DIRECTORY = (
        PROJECT_DIRECTORY / results_directory / "simulations_data"
    )
    # Each key will be an integrator with with a list of of tuples of the form
    # (h, positional error, energy error)
    results = {} 

    # All simulations have the same parameters except for the type of integrator and
    # the step size.
    for simulation in sorted(OUTPUT_DIRECTORY.iterdir()):
        # Get the simulation config
        simulation_config_path = simulation / "config.json"
        config = json.loads(
            simulation_config_path.read_text()
        )

        # Get the simulation data
        t, x, v = np.loadtxt(
            simulation / "state.csv", delimiter=",", skiprows=1, unpack=True
        )

        # Simulation parameters
        k = config["system"]["k"]
        m = config["system"]["m"]
        x_0 = config["system"]["x_0"]
        v_0 = config["system"]["v_0"]

        # Parameters we need for the exact calculation
        omega = np.sqrt(k / m)
        tau = t[-1] - config["t_0"]

        # Exact final position
        x_exact = x_0 * np.cos(omega * tau) + (v_0 / omega) * np.sin(omega * tau)

        # Exact inital and final energy
        E_0 = 0.5 * m * v_0**2 + 0.5 * k * x_0**2

        E = 0.5 * m * v**2 + 0.5 * k * x**2

        # Append tuple
        results.setdefault(config["integrator"], []).append(
            (config["h"], abs(x[-1] - x_exact), np.max(np.abs(E - E_0)))
        )

    # Create positional error plot
    for name, rows in results.items():
        # Get tuple data
        h, positional_err, energy_err = np.array(sorted(rows)).T

        # Approximate the slope on a log scale
        slope = np.polyfit(np.log(h), np.log(positional_err), 1)[0]

        # Plot on a log log scale
        plt.loglog(
            h,
            positional_err,
            "o-", label=f"{name} (approximate slope {slope:.2f})"
        )

    plt.title("Comparing Positional Convergence of a Simple Spring System")
    plt.xlabel("Step Size (h)")
    plt.ylabel("Positional Error (|x(T) - x_exact(T)|)")
    plt.legend()
    Path(
        results_directory / 
        "figures" 
    ).mkdir(exist_ok=True) 

    plt.savefig(
        results_directory /
        "figures" /
        "simple_spring_positional_convergence.png"
    )


    plt.show()