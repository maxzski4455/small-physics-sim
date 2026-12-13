from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

"""
Creates a plot of energy simulated from a simple spring.
"""

# Project root directory
project_directory = Path(__file__).resolve().parent.parent

# Currently csv has no header but we know it should be ['t', 'x', 'v']
simulated_data = pd.read_csv(
    project_directory / "simple_spring_sim_state.csv", names=['t', 'x', 'v']
)

# Simulated energy calculations
simulated_data['E'] = (
    0.5 * 5.0 * simulated_data.v**2 + 0.5 * 10.0 * simulated_data.x**2
)

# Exact energy
exact_energy = (
    0.5 * 5.0 * simulated_data.v.iloc[0]**2 + 
    0.5 * 10.0 * simulated_data.x.iloc[0]**2
) 


fig, ax = plt.subplots()
ax.plot(simulated_data.t, simulated_data.E, label="Simulated")
ax.axhline(exact_energy, linestyle="--", color='green', label="Exact")
ax.legend()

fig.savefig("test.png")

plt.show()