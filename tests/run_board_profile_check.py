#!/usr/bin/env python3
"""Verify Plus geometry/capabilities and that another native profile stays unchanged."""

import os
import shlex
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix="sim-profile-") as directory:
    program = Path(directory) / "probe"
    command = [
        os.environ.get("CXX", "c++"),
        "-std=c++17",
        f"-I{root / 'src'}",
        str(root / "tests/board_profile_check.cpp"),
        "-o",
        str(program),
    ]
    for device in ("METALIO_EINK4_PLUS", "X3"):
        subprocess.run([*command, f"-DSIMULATOR_DEVICE_{device}"], check=True)
        subprocess.run([program], check=True)

    for invalid in ("SIMULATOR_DEVICE_X3", "SIMULATOR_DISPLAY_UC8279"):
        result = subprocess.run(
            [*command, "-DSIMULATOR_DEVICE_METALIO_EINK4_PLUS", f"-D{invalid}"],
            capture_output=True, text=True,
        )
        assert result.returncode != 0, invalid
        assert ("Select at most one simulated device" if invalid == "SIMULATOR_DEVICE_X3"
                else "Metalio E-Ink 4 Plus uses EPDiy") in result.stderr, result.stderr

    sdl_flags = shlex.split(subprocess.check_output(
        ["sdl2-config", "--cflags", "--libs"], text=True,
    ))
    subprocess.run([
        os.environ.get("CXX", "c++"),
        "-std=c++17",
        "-DSIMULATOR_DEVICE_METALIO_EINK4_PLUS",
        f"-I{root / 'tests/native-stubs'}",
        f"-I{root / 'src'}",
        str(root / "tests/metalio_display_check.cpp"),
        str(root / "src/HalDisplay.cpp"),
        *sdl_flags,
        "-o", str(program),
    ], check=True)
    subprocess.run([program], check=True)

print("PASS: Plus/X3 profiles, conflicting selectors, large blits and bezel transforms")
