from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt
import json

"""
Creates a plot of energy simulated from a simple spring.
"""

# Project root directory
project_directory = Path(__file__).resolve().parent.parent

output_directory = project_directory / "output"

# Simulations
simulations = []

# Loop over configs
for config_path in sorted(output_directory.glob("*/config.json")):
    config = json.loads(config_path.read_text())
    data = pd.read_csv(config_path.parent / "state.csv")
    simulations.append(
        {
            "config": config,
            "data": data
        }
    )

fig, ax = plt.subplots()

for simulation in simulations:
    config = simulation["config"]
    data = simulation["data"]
    # Simulated energy calculations
    data['E'] = (
        0.5 * config["system"]["m"] * data.v**2 + 0.5 * config["system"]["k"] * data.x**2
    )

    # Exact energy
    exact_energy = (
        0.5 * config["system"]["m"] * data.v.iloc[0]**2 + 
        0.5 * config["system"]["k"] * data.x.iloc[0]**2
    ) 

    ax.plot(data.t, data.E, label=config["integrator"])

ax.set_title("Comparing Integrator Errors")
ax.axhline(exact_energy, linestyle="--", color='green', label="Exact")
ax.set_xlabel("Time (s)")
ax.set_ylabel("Total Energy (J)")
ax.legend()

fig.savefig(project_directory / "figures/Comparing_Simulated_Energy.png")

plt.show()