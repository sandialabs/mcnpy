# On Windows we need to call os.add_dll_directory for the location of the HDF5 libraries
# found by CMake during installation. This is a bit of a pain but this is my solution
# CMake writes the location of the found directory to a file during the build process.
# It then moves the file next to the installed _mcnpy_impl.pyd file.
# Before import ._mcnpy_impl, we read the contents of the file for the determined
# location of the HDF5 library and call add_dll_directory.

import sys
import os
import platform

def _add_dll_directories():
    """
    Helper to ensure DLLs are found on Windows.
    1. Adds the package directory (for core_lib.dll).
    2. Scans PATH for HDF5 and adds it if found.
    """
    if platform.system() != "Windows":
        return

    # 1. Add the directory where this __init__.py lives
    # This finds 'mcnpy_core.dll'
    package_dir = os.path.dirname(__file__)
    os.add_dll_directory(package_dir)

    # 2. Check if we are in a "Repaired Wheel" (Delvewheel)
    # If delvewheel ran, it created this special file. We don't need to do anything else.
    if os.path.exists(os.path.join(package_dir, ".libs")):
        return 

    # 3. DEVELOPER MODE: Scan system PATH for hdf5.dll
    # Since Python 3.8+ ignores PATH, we must manually read PATH and 
    # feed valid directories into os.add_dll_directory()
    path_env = os.environ.get("PATH", "")
    for directory in path_env.split(os.pathsep):
        if not directory or not os.path.isdir(directory):
            continue
            
        # Optimization: Only add the directory if it actually contains HDF5
        # This prevents errors from adding invalid/protected paths
        hdf5_path = os.path.join(directory, "hdf5.dll")
        if os.path.exists(hdf5_path):
            try:
                os.add_dll_directory(directory)
                # Found it! No need to keep searching.
                break 
            except OSError:
                continue

# If we're using a jupyter notebook, pip editable installs don't how stdout gets redirected
# we temporarily adjust it and then set it back after the import is finished
def is_running_in_notebook():
    try:
        # Check if get_ipython exists and is callable
        if callable(get_ipython):
            return True
    except NameError:
        return False

if is_running_in_notebook():
    original_stdout = sys.stdout
    original_stderr = sys.stderr
    sys.stdout = open(os.devnull, "w")
    sys.stderr = open(os.devnull, "w")

_add_dll_directories()

try:
    from .mcnpy_py import *
except ImportError as e:
    # Helpful error if the binary is missing/broken
    raise ImportError(f"Failed to import compiled extension 'mcnpy_py'.\nOriginal Error: {e}")

from .mcnp import *

if is_running_in_notebook():
    sys.stdout.close()
    sys.stderr.close()
    sys.stdout = original_stdout
    sys.stderr = original_stderr

del os, sys, platform, _add_dll_directories