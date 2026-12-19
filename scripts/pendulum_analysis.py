from pathlib import Path
import argparse
import copy
import json
import subprocess
import shutil

from plotting import plot_energy

def main():
    parser = argparse.ArgumentParser()

    # The config_path will be the base config for the simulation
    parser.add_argument(
        "config_path",
        type=Path,
        help="base config, e.g. configs/simple_spring_config.json"
    )
    args = parser.parse_args()

    # Read base config
    config = json.loads(
        args.config_path.read_text()
    )

    plot_energy(config)


if __name__ == "__main__":
    main()