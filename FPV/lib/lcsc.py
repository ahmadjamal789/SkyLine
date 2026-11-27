import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def find_easyeda2kicad():
    """Find the easyeda2kicad command (pipx installs it to ~/.local/bin)."""
    path = shutil.which("easyeda2kicad")
    if path:
        return path
    fallback = os.path.expanduser("~/.local/bin/easyeda2kicad")
    if os.path.isfile(fallback):
        return fallback
    return None


def run_easyeda2kicad_from_file(input_file, output_prefix):
    input_file = os.path.expanduser(input_file)
    output_prefix = os.path.expanduser(output_prefix)

    if not os.path.isfile(input_file):
        print(f"Error: File not found: {input_file}")
        return 2

    exe = find_easyeda2kicad()
    if not exe:
        print("Error: 'easyeda2kicad' not found. Install it with: pipx install easyeda2kicad")
        return 3

    # The output is a library prefix, not a folder: "lib/FPV" creates
    # FPV.kicad_sym, FPV.pretty/ and FPV.3dshapes/ next to it.
    os.makedirs(os.path.dirname(output_prefix) or ".", exist_ok=True)

    with open(input_file, "r", encoding="utf-8") as f:
        # ignore blank lines and comments
        lines = [line.strip() for line in f if line.strip() and not line.lstrip().startswith("#")]

    if not lines:
        print("No LCSC IDs found in input file.")
        return 0

    failed = []
    for idx, lcsc_id in enumerate(lines, start=1):
        cmd = [
            exe,
            "--full",
            f"--lcsc_id={lcsc_id}",
            f"--output={output_prefix}",
            "--overwrite",
        ]
        print(f"[{idx}/{len(lines)}] Running: {' '.join(cmd)}")
        try:
            subprocess.run(cmd, check=True)
        except subprocess.CalledProcessError as e:
            print(f"Error processing {lcsc_id}: {e}")
            failed.append(lcsc_id)
        except FileNotFoundError as e:
            print(f"Executable not found: {e}")
            return 3

    if failed:
        print(f"Done, but these failed: {', '.join(failed)}")
        return 1

    print("All parts converted.")
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description="Run easyeda2kicad for a list of LCSC IDs.")
    parser.add_argument("input_file", nargs="?", default=os.path.join(HERE, "lcsc.txt"),
                        help="Path to file with one LCSC ID per line (default: lcsc.txt next to this script)")
    parser.add_argument("output_prefix", nargs="?", default=os.path.join(HERE, "FPV"),
                        help="Library path prefix (default: 'FPV' next to this script)")
    args = parser.parse_args(argv)

    sys.exit(run_easyeda2kicad_from_file(args.input_file, args.output_prefix))


if __name__ == "__main__":
    main()