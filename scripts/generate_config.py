import argparse
import json
import copy
import sys
import numpy as np
from pathlib import Path


def generate_config(
        base_config : dict,
        spec : dict,
        rng = None,
        show_config : bool = False
    ) -> dict:
    """
    Script that generates a config for a simulaiton. The spec is used to 
    determine how the base config is populated. The method will then output 
    the config to the command line to be fed into the simulaiton.
    """
    # base config
    config = copy.deepcopy(base_config)

    # Get the quantities that the function will edit. This is also a dict.
    config_state = config["system"]["state"]

    # Populate the initial values of the base config.
    for variable_key, variable_dict in spec["state"].items():
        # Validate the variable
        if variable_key not in config_state.keys():
            raise KeyError(
                f'Variable: {variable_key!r} not found in the base config. '
                f'Variables in the base config are: '
                f'{list(config_state.keys())}'
            )
        # Same value for all objects.
        if variable_dict["kind"] == "value":
            config_state[variable_key] = (
                [variable_dict["value"]] * spec["number_of_objects"]
            )
        # Samples a value from a uniform distribution for each object. 
        elif variable_dict["kind"] == "uniform":
            config_state[variable_key] = (
                rng.uniform(
                    variable_dict["low"],
                    variable_dict["high"],
                    spec["number_of_objects"]
                ).tolist()
            )

        # Validate the type of data
        else:
            raise ValueError(
                f'Unknown kind of {variable_dict["kind"]!r} '
                f'Must be either strings: '
                f'value, '
                f'uniform'
            )

    # Pendulum case
    if config["system"]["name"] == "pendulum":
        config["system"]["n_rods"] = spec["number_of_objects"]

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

    args = parser.parse_args()

    # Read specs and base config.
    with open(args.sweep_spec_path) as f0:
        spec = json.load(f0)
        with open(spec["base_config_path"]) as f1:
            base_config = json.load(f1)

    # Number of objects
    if args.n is not None: 
        spec["number_of_objects"] = args.n

    # Set random number generator
    if args.seed is not None:
        rng = np.random.seed(args.seed)
    else:
        rng = np.random.default_rng()

    # Create the config
    config = generate_config(
        base_config,
        spec,
        args.show_config,
        rng
    )

    # Output to command line.
    json.dump(config, sys.stdout, indent=2)
