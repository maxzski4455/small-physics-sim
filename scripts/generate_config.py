import argparse
import json
from pathlib import Path


CONFIGS_PATH = Path()
PROJECT_DIR = Path(__file__).resolve().parents[2]

def generate_config(
        config_path : Path,
        number_of_objects : int,
        show_config : bool = False
    ):
    """
    Script that generates a config for a simulaiton. The script simply edits the
    config of the simulation that lives in the configs directory.
    """

    # Read the base config
    with open(config_path, "r") as file:
        config_dict = json.load(file)

    # Get the quantities that the function will edit. This is also a dict.
    config_state_quantities = config_dict["system"]["state"]

    # For now it will just create a uniform set of objects based on 
    # the first value that is in the given quantitiy.

    for quantity in config_state_quantities.keys():
        config_state_quantities[quantity] = (
            [config_state_quantities[quantity][0]] * number_of_objects
        )

    # Pendulum case
    if config_dict["system"]["name"] == "pendulum":
        config_dict["system"]["n_rods"] = number_of_objects

    if show_config:
        print(json.dumps(config_dict, indent=4))
    
    # Write config dict to a config.json
    with open(config_path, "w") as file:
        json.dump(config_dict, file, indent=4)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generates a config for a sim")
    parser.add_argument(
        "config_path",
        type=Path,
        help="Path to a config.json file that is used for running sims."
    )
    parser.add_argument(
        "n_objects",
        type=int,
        help="Number of objects to put within the config."
    )
    parser.add_argument(
        "--show_config",
        action="store_true",
        help="Displays the config before writing to file if given."
    )

    args = parser.parse_args()

    generate_config(args.config_path, args.n_objects, args.show_config)