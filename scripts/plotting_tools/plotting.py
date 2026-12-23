from pathlib import Path
import json
import string
import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.ticker import FixedLocator, FixedFormatter, NullFormatter, NullLocator


def plot_positional_errors(
    results: dict,
    config: dict,
    fig_dir : Path,
    display_fig: bool = True
):
    """
    Currently only works for the simple spring simulaiton.

    Plots positional errors w.r.t step size.

    Dictionary that holds the simulated data. The dictionaries key values should
    be the name of whatever integrator was used. 

    Dictionary that gives the parameteres used for thesimulations.

    Path that tells the function which directory to store 
    the figure in.

    Bool value that determines if to display the plot.
    """
    # Currently not very robust but that is okay.
    fig, ax = plt.subplots(figsize=(9,5))
    ax.set_xscale("log")
    h_values = set()
    for name, rows in results.items():
        # Get tuple data from each simulaiton
        h, final_positional_error, energy_err, maximum_positional_error = (
            np.array(sorted(rows)).T
        )

        # Approximate the slope on a log scale
        slope = np.polyfit(np.log(h), np.log(maximum_positional_error), 1)[0]
        slope = np.polyfit(np.log(h), np.log(maximum_positional_error), 1)[0]
        h_values.update(h)

        # Plot on a log log scale
        ax.loglog(
            h,
            maximum_positional_error,
            "o-", label=f"{name} (approximate slope {slope:.2f})"
        )

    # Sort h_values
    h_values = sorted(h_values)

    s = config["system"]
    info = (f"k = {s['k']}, m = {s['m']}\n"
            f"x₀ = {s["state"]['x_0']}, v₀ = {s["state"]['v_0']}\n"
            f"t ∈ [{config['t_0']}, {config['t_final']}]")

    
    ax.set_title("Maximum positional error of a simple spring")
    ax.set_xlabel("Step Size (h)")
    ax.set_ylabel("Positional Error (max{|x(t) - x_exact(t)|})")

    # Scientific notation both axies
    ax.xaxis.set_major_locator(FixedLocator(h_values))
    ax.xaxis.set_major_formatter(FixedFormatter([f"{v:.2e}" for v in h_values]))
    ax.xaxis.set_minor_locator(NullLocator())   
    ax.tick_params(axis="x", labelrotation=30)
    for lbl in ax.get_xticklabels():
        lbl.set_ha("right")
    ax.legend()

    # Legend and parameters outside the plot, on the right
    ax.text(1.02, .5, info, transform=ax.transAxes, va="bottom", ha="left",
            fontsize=9, family="monospace",
            bbox=dict(boxstyle="round,pad=0.5", facecolor="0.95", edgecolor="0.7"))

    fig_dir.mkdir(parents=True, exist_ok=True)

    fig.subplots_adjust(right=0.75)   # axes use the left 75% of the figure
    fig.savefig(fig_dir / "simple_spring_positional_errors.png",
                dpi=200, bbox_inches="tight")

    if display_fig:
        plt.show()
    else:
        plt.close(fig)

def plot_quantity_vs_time(
    config: dict,
    quantity: string,
    display_fig: bool = True 
):
    results_path = Path(config["output_directory"])
    fig_dir = results_path 
    sim_data = pd.read_csv(
        results_path / "state.csv"
    )
    print(sim_data.columns)

    print(sim_data["E"])
    # Currently not very robust but that is okay.
    fig, ax = plt.subplots(figsize=(9,5))

    ax.plot(sim_data["t"], sim_data[quantity])

    ax.set_title(f'{quantity} over simulation duration')

    ax.set_xlabel("Time")
    ax.set_ylabel(quantity)

    ax.grid(True)


    fig_dir.mkdir(parents=True, exist_ok=True)

    fig.subplots_adjust(right=0.75)   # axes use the left 75% of the figure
    fig.savefig(fig_dir / f'{quantity}_vs_t_fig.png',
                dpi=200, bbox_inches="tight")

    if display_fig:
        plt.show()
    else:
        plt.close(fig)