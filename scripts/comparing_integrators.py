from pathlib import Path
import argparse
import copy
import json
import subprocess
import tempfile

"""
Loop over 3 integrators with the same simulation and compare the error.
I want to store the results in the 
"""

PROJECT_DIRECTORY = Path(__file__).resolve().parent.parent.parent
SIMULATION_EXE = PROJECT_DIRECTORY / "build/simple_spring_example"

INTEGRATORS = ["euler", "semi_implicit_euler", "rk4"]

def main():
    parser = argparse.ArgumentParser(
        description= (
            "Run every integrator on one config with the same parameters"
            )
        )
    
    # The config_path will a path the the config for the simulation
    parser.add_argument(
          "config_path",
          type=Path,
          help="base config, e.g. configs/simple_spring_config.json"
          )

    args = parser.parse_args()

    base_config = json.loads(
        args.config_path.read_text()
    )

    # Compile the program
    subprocess.run(
        ["cmake", "--build", PROJECT_DIRECTORY / "build"],
        check=True
    )

    # We write to a temporary folder so we can input our configs into our cpp 
    # program because we read the json from argv[1].
    # It would be nice to feed the json directly into the progam.
    # We can make this change later. The temp file is destroyed afterwards.
    with tempfile.TemporaryDirectory() as tmp:
        for integrator in INTEGRATORS:
            # Copy the base config
            config = copy.deepcopy(base_config)

            # Assign the integrator
            config["integrator"] = integrator

            # Write the config to a temporary file
            config_path = Path(tmp) / f"{integrator}.json"
            config_path.write_text(json.dumps(config, indent=2))

            # Feed the config to the program and run the simulation 
            subprocess.run(
                [SIMULATION_EXE, config_path],
                check=True,
                cwd=PROJECT_DIRECTORY 
            )

if __name__ == "__main__":
    main()
