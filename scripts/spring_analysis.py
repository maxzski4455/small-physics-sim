"""
Plots the final positinal errors from spring simulations 
ran by different integrators.
"""
from pathlib import Path
import json
import numpy as np

PROJECT_DIRECTORY = Path(__file__).resolve().parent.parent

def simple_spring_errors(results_directory : Path):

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
        t, x, v, E = np.loadtxt(
            simulation / "state.csv", delimiter=",", skiprows=1, unpack=True
        )

        # Simulation parameters
        k = config["system"]["k"]
        m = config["system"]["m"]
        x_0 = config["system"]["state"]["x_0"]
        v_0 = config["system"]["state"]["v_0"]

        # Parameters we need for the exact calculation
        omega = np.sqrt(k / m)
        tau = t[-1] - config["t_0"]

        # Exact final position
        x_final_exact = x_0 * np.cos(omega * tau) + (v_0 / omega) * np.sin(omega * tau)

        x_exact = x_0*np.cos(omega*(t - t[0])) + (v_0/omega)*np.sin(omega*(t - t[0]))
        maximum_positional_error = np.max(np.abs(x - x_exact))

        # Exact inital and final energy
        E_0 = 0.5 * m * v_0**2 + 0.5 * k * x_0**2

        E = 0.5 * m * v**2 + 0.5 * k * x**2

        # Append tuple
        results.setdefault(config["integrator"], []).append(
            (
                config["h"],
                abs(x[-1] - x_final_exact),
                np.max(np.abs(E - E_0)),
                np.max(np.abs(x - x_exact))
            )
        )
    return results