import argparse
import json
import copy
import sys
import numpy as np
from pathlib import Path


def generate_config(
        base_config : dict,
        spec : dict,
        show_config : bool = False,
        rng = None
    ) -> dict:
    """
    Script that generates a config for a simulaiton. The spec is used to 
    determine how the base config is populated. The method will then output 
    the config to the command line to be fed into the simulaiton.
    """
    # base config
    config = copy.deepcopy(base_config)

    # Get the quantities that the function will edit. This is also a dict.
    config_state_variables = config["system"]["state"]

    # Populate the initial values of the base config.
    for variable, var_dict in spec["state_variables"].items():
        # Same value for all objects.
        if var_dict["kind"] == "value":
            config_state_variables[variable] = (
                [var_dict["value"]] * spec["number_of_objects"]
            )
        # Samples a value from a uniform distribution for each object. 
        elif var_dict["kind"] == "uniform":
            config_state_variables[variable] = (
                rng.uniform(
                    var_dict["low"],
                    var_dict["high"],
                    spec["number_of_objects"]
                ).tolist()
            )

    # Pendulum case
    if config["system"]["name"] == "pendulum":
        config["system"]["n_rods"] = spec["number_of_objects"]

    # Prints the config as a json.
    if show_config:
        print(json.dumps(config, indent=4))

    return config
    
 


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generates a config for a sim")

    # Path to the sweep spec
    parser.add_argument(
        "sweep_spec_path",
        type=Path,
        help="Path to the sweep spec such as config/sweeps/sweep_spec.json"
    )
    # Seed for random number generator
    parser.add_argument(
        "--seed",
        type=int,
        help="Seed for rng. Integer"

    )

    # Number of objects
    parser.add_argument(
        "--n",
        type=int,
        help="Number of objects"
    )

    # Option to show the config
    parser.add_argument(
        "--show_config",
        action="store_true",
        help="Displays the config on the command line."
    )

    args = parser.parse_args()

    # Read specs and base config.
    with open(args.sweep_spec_path) as f0:
        spec = json.load(f0)
        with open(spec["base_config_path"]) as f1:
            base_config = json.load(f1)

    # Number of objects
    if args.n: 
        spec["number_of_objects"] = args.n

    # Set random number generator
    rng = np.random.default_rng(args.seed)

    # Create the config
    config = generate_config(
        base_config,
        spec,
        args.show_config,
        rng
    )

    # Output to command line.
    json.dump(config, sys.stdout, indent=2)