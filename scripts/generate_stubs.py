from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path



def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--module", default="mcnpy.mcnpy_py")
    parser.add_argument("--output-root", required=True)
    parser.add_argument("--build-dir", required=True)
    parser.add_argument("--source-package-dir", required=True)
    parser.add_argument("--dll-dir", action="append", default=[])
    args = parser.parse_args()

    output_root = Path(args.output_root).resolve()
    build_dir = Path(args.build_dir).resolve()
    source_package_dir = Path(args.source_package_dir).resolve()
    dll_dirs = [Path(d).resolve() for d in args.dll_dir]

    output_root.mkdir(parents=True, exist_ok=True)

    staging_root = build_dir / "_stubgen_staging"
    staging_package_dir = staging_root / "mcnpy"
    staging_package_dir.mkdir(parents=True, exist_ok=True)

    (staging_package_dir / "__init__.py").write_text("# Stub generation staging package\n", encoding="utf-8")

    for typed_file in source_package_dir.glob("*.typed"):
        shutil.copy2(typed_file, staging_package_dir / typed_file.name)

    extension_candidates = list(build_dir.glob("mcnpy_py*.pyd")) + list(build_dir.glob("mcnpy_py*.so"))
    if not extension_candidates:
        raise FileNotFoundError(f"Could not find built extension for mcnpy_py in {build_dir}")

    core_candidates = list(build_dir.glob("mcnpy_core.dll")) + list(build_dir.glob("libmcnpy_core*.so")) + list(build_dir.glob("mcnpy_core*.dylib"))
    if not core_candidates:
        raise FileNotFoundError(f"Could not find built core library for mcnpy_core in {build_dir}")

    staged_extension = staging_package_dir / extension_candidates[0].name
    staged_core = staging_package_dir / core_candidates[0].name
    shutil.copy2(extension_candidates[0], staged_extension)
    shutil.copy2(core_candidates[0], staged_core)

    env = dict(os.environ)

    pythonpath_entries = [str(staging_root)]
    if env.get("PYTHONPATH"):
        pythonpath_entries.append(env["PYTHONPATH"])
    env["PYTHONPATH"] = os.pathsep.join(pythonpath_entries)

    registered_dll_dirs = [str(staging_package_dir)] + [str(d) for d in dll_dirs if d.is_dir()]
    path_entries = registered_dll_dirs.copy()
    if env.get("PATH"):
        path_entries.append(env["PATH"])
    env["PATH"] = os.pathsep.join(path_entries)


    stubgen_code = "\n".join(
        [
            "import json",
            "import os",
            "import runpy",
            "import sys",
            f"dll_dirs = {json.dumps(registered_dll_dirs)}",
            "handles = []",
            "if hasattr(os, 'add_dll_directory'):",
            "    for dll_dir in dll_dirs:",
            "        handles.append(os.add_dll_directory(dll_dir))",
            f"sys.argv = ['pybind11_stubgen', {args.module!r}, '-o', {str(output_root)!r}]",
            "runpy.run_module('pybind11_stubgen', run_name='__main__')",
        ]
    )

    subprocess.run(
        [sys.executable, "-c", stubgen_code],
        check=True,
        env=env,
    )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())