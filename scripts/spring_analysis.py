"""
Plots the final positinal errors from spring simulations 
ran by different integrators.
"""
from pathlib import Path
import json
import numpy as np
import matplotlib.pyplot as plt

PROJECT_DIRECTORY = Path(__file__).resolve().parent.parent

def generate_plot(results_directory : Path, base_config : json):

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

    s = base_config["system"]
    info = (f"k = {s['k']}, m = {s['m']}\n"
            f"x₀ = {s['x_0']}, v₀ = {s['v_0']}\n"
            f"t ∈ [{base_config['t_0']}, {base_config['t_final']}]")

    fig, ax = plt.subplots(figsize=(9, 5))
    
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

    # # One line per integrator
    # for name, rows in results.items():
    #     h, positional_err, energy_err = np.array(sorted(rows)).T
    #     slope = np.polyfit(np.log(h), np.log(positional_err), 1)[0]
    #     ax.loglog(h, positional_err, "o-", markersize=5, linewidth=1.5,
    #               label=f"{name.replace('_', ' ')}  (slope ≈ {slope:.2f})")

    ax.set_title("Positional convergence of a simple spring")
    ax.set_xlabel("Step Size (h)")
    ax.set_ylabel("Positional Error (|x(T) - x_exact(T)|)")
    ax.legend()

    # Legend and parameters outside the plot, on the right
    #ax.legend(loc="upper left", bbox_to_anchor=(1.02, 1.0),
    #          title="Integrator", frameon=False)
    ax.text(1.02, .5, info, transform=ax.transAxes, va="bottom", ha="left",
            fontsize=9, family="monospace",
            bbox=dict(boxstyle="round,pad=0.5", facecolor="0.95", edgecolor="0.7"))

    figure_dir = results_directory / "figures"
    figure_dir.mkdir(parents=True, exist_ok=True)

    fig.subplots_adjust(right=0.75)   # axes use the left 75% of the figure
    fig.savefig(figure_dir / "simple_spring_positional_convergence.png",
                dpi=200, bbox_inches="tight")

    plt.show()
    
  
    # plt.title("Comparing Positional Convergence of a Simple Spring System")
    # plt.xlabel("Step Size (h)")
    # Path(
    #     results_directory / 
    #     "figures" 
    # ).mkdir(exist_ok=True) 

    # plt.savefig(
    #     results_directory /
    #     "figures" /
    #     "simple_spring_positional_convergence.png"
    # )


    # plt.show()