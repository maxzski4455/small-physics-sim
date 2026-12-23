import subprocess
import json
import numpy as np
import argparse
from generate_config import generate_config
from pathlib import Path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Generates training data for a model."
    )

    # Path to the sweep spec
    parser.add_argument(
        "sweep_spec_path",
        type=Path,
        help="Path to the sweep spec such as config/sweeps/sweep_spec.json"
    )

    # Number of objects
    parser.add_argument(
        "-n",
        "--number_of_runs",
        type=int,
        help="Number of runs"
    )

    # Output directory name
    parser.add_argument(
        "-o",
        "--output_dir_name",
        type=str,
        help="Name of the directory where the runs will be stored in output."
    )

    parser.add_argument(
        "-s",
        "--seed",
        type=int,
        help="Seed for random number generator."
    )

    args = parser.parse_args()

    # Read specs and base config.
    with open(args.sweep_spec_path) as f0:
        spec = json.load(f0)
        with open(spec["base_config_path"]) as f1:
            base_config = json.load(f1)

    # Set the number of runs if not given
    if args.n is not None:
        spec["number_of_runs"] = args.n
    elif args.n is None and "number_of_runs" not in spec.keys():
        raise AssertionError(
            f"Number of runs is not not given. Please provide an input argument"
            f" -n or insert 'number_of_runs' in the sweep spec"
        )

    # Set output directory for training data
    if args.output_dir_name is not None:
        output_dir_name = f'output/{args.output_dir_name}/'
    else:
        output_dir_name = 'output/train/'

    # Set random number generator
    if args.seed is not None:
        rng = np.random.default_rng(args.seed)
    elif "seed" in spec.keys(): 
        rng = np.random.default_rng(spec["seed"])
    else:
        rng = np.random.default_rng()

    # Create output directory
    output_dir_path = Path(output_dir_name)
    output_dir_path.mkdir(parents=True, exist_ok=True)

    # Write base config to the output directory
    base_config_path = output_dir_path / "base_config.json"
    with base_config_path.open("w") as f:
        json.dump(base_config, f, indent=4)
    
    # Write the sweep spec to the output directory
    sweep_spec_path = output_dir_path / "sweep_spec.json"
    with sweep_spec_path.open("w") as f:
        json.dump(spec, f, indent=4)

    # Generate data
    for i in range(args.n):
        # Run id
        base_config["output_directory"] = output_dir_name + f'runs/run_{i:04d}/'
        # Config for the run
        config = generate_config(
            base_config,
            spec,
            rng,
        )

        # Run simulation
        subprocess.run(
            ["build/pendulum_example", '-'],
            input=json.dumps(config).encode(),
            check=True
        )
        print(f'Run number: {i}')