from pathlib import Path
import argparse
import copy
import json
import subprocess
import shutil

from spring_analysis import simple_spring_errors
from plotting_tools.plotting import plot_positional_errors

"""
Loop over 3 integrators with the same simulation and compare the error.
I want to store the results in the 
"""

PROJECT_DIRECTORY = Path(__file__).resolve().parent.parent
SIMULATION_EXE = PROJECT_DIRECTORY / "build/simple_spring_example"

INTEGRATORS = ["euler", "semi_implicit_euler", "rk4"]

def main():
    parser = argparse.ArgumentParser(
        description= (
            "Run every integrator on one config with the same parameters"
            )
        )
    
    # The config_path will be the base config for the simulation
    parser.add_argument(
        "config_path",
        type=Path,
        help="base config, e.g. configs/simple_spring_config.json"
    )

    parser.add_argument(
        "--h",
        type=float,
        default=-1.0,
        help="Inital h"
    )

    # Number of times to half the step size
    parser.add_argument(
        "--nhalves",
        type=int,
        default=0,
        help="Number of times to half h after running the base config"
    )

    parser.add_argument(
        "--generate_plots",
        action="store_true",
        help="If given it will run the spring_convergence.py script." \
             "Creates plot of positional errors vs step size."
    )

    args = parser.parse_args()

    # Read base config
    base_config = json.loads(
        args.config_path.read_text()
    )

    # Configure base config h if a h was given.
    if(args.h > 0):
        base_config["h"] = args.h

    # Creates the directory name. The name includes the integrator and step size. 
    # Each result will live in a directory that names off the parameters used in
    # the run. These directories will have the format
    #   sim_name-t_0-t_final-statring_h_size-nhalves
    # Inside this directory the results of the indiviudal simulations will have the
    # following format
    #   sim_name-integrator-t_0-t_final-starting_h_size-nhalves
    #
    # Configure the base output directory
    base_config["output_directory"] = (
        f'{base_config["output_directory"]}/comparing_integrators/'
        f'{base_config["system"]["name"]}-'
        f't{base_config["t_0"]}-'
        f'T{base_config["t_final"]}-'
        f'{base_config["h"]}-'
        f'{args.nhalves}/'
    )



    # Compile the program
    subprocess.run(
        [
            "cmake",
            "--build",
            "build",
            "-t",
            "simple_spring_example"
        ],
        check=True
    )

    # We can now input the config file directly so there is no need for using
    # a temporary directory. If we want to we can still feed the path to a 
    # config.

    for integrator in INTEGRATORS:
        # Loop over the number of times the base config says to halve the 
        # step size. 
        for number_of_halves in range(0, args.nhalves + 1):
            # Copy the base config
            config = copy.deepcopy(base_config)

            config["h"] /= 2**(number_of_halves)

            # Assign the integrator
            config["integrator"] = integrator

            # Change output directory
            config["output_directory"] = (
                f'{config["output_directory"]}simulations_data/'
            )

            # # Write the config to a temporary file
            # config_path = Path(tmp) / f"{integrator}.json"
            # config_path.write_text(json.dumps(config, indent=2))

            print(f"Running simulation: ")
            print(f"\t Integrator: {config['integrator']}")
            print(f"\t h: {config['h']}")
            print(config)
            # Feed the config directly to the program and run the simulation
            subprocess.run(
                [
                    SIMULATION_EXE,
                    "-"
                ],
                input=json.dumps(config).encode(), # Dict to json formatted string
                check=True,
                cwd=PROJECT_DIRECTORY 
            )

    # Save base config for this simulation
    shutil.copyfile(
        args.config_path,
        Path(f'{base_config["output_directory"]}/base_config.json')
    )
    if args.generate_plots:
        output_path = Path(base_config["output_directory"])
        error_results = simple_spring_errors(
            output_path
        )
        plot_positional_errors(
            error_results,
            base_config,
            output_path,
            display_fig=True
        )

if __name__ == "__main__":
    main()
