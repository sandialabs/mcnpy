import subprocess
import tempfile
import shutil
from contextlib import contextmanager
import os

import time

def set_mcnp_environment(MCNP630_ROOT=None, MCNP630_DATA=None):

    if MCNP630_ROOT is not None:
        os.environ["MCNP630_ROOT"] = str(MCNP630_ROOT)

    if MCNP630_DATA is not None:
        os.environ["MCNP630_DATA"] = str(MCNP630_DATA)

    # look for MCNP install if MCNPPATH not set
    if "MCNP630_ROOT" not in os.environ:
        raise FileNotFoundError("MCNP630_ROOT is not set")
    if "MCNP630_DATA" not in os.environ:
        raise FileNotFoundError("MCNP630_DATA is not set")

    if os.name != "nt":
        raise ValueError("Currently only implemented for Windows")

    # we have MCNP paths, re-implement mcnp_630_env.bat settings
    os.environ["MCNP630_PATH"] = os.environ["MCNP630_ROOT"] + r"\mcnp-6.3.0-Windows\bin"
    os.environ["MCNP630_PATH"] += (
        os.pathsep + os.environ["MCNP630_ROOT"] + r"\mcnp-6.3.0-Qt-preview-Windows\bin"
    )
    os.environ["MCNP630_PATH"] += (
        os.pathsep + os.environ["MCNP630_ROOT"] + r"\mcnp-6.3.0-Windows-MS-MPI\bin"
    )
    os.environ["MCNP630_PATH"] += (
        os.pathsep + os.environ["MCNP630_DATA"] + r"\nd_manager"
    )
    os.environ["DATAPATH"] = os.environ["MCNP630_DATA"] + r"\MCNP_DATA"
    os.environ["ISCDATA"] = os.environ["DATAPATH"] + r"\ISC_DATA-2.1"

    # if all good add MCNPPATH to PATH
    os.environ["PATH"] = os.environ["MCNP630_PATH"] + os.pathsep + os.environ["PATH"]


def clean_directory(clean_dir):
    shutil.rmtree(clean_dir)


@contextmanager
def run_mcnp(card, card_params=None, extra_args=None, cores=1, outdir=None, clean=True):
    """Python interface for running MCNP programs.

    Parameters
    ----------
    card : str
        MCNP input card, can contain variable expressions using str.format(params)
    card_params : dict, optional
        Values to apply on MCNP input card
    extra_args: dict
        Dictionary of additional arguments for MCNP, eg `mcnp $KEY=$VALUE`
    cores : int
        Number of CPU cores for MCNP to run on
    outdir, str, optional
        Directory within which to run MCNP
    clean : bool
        Clean the temporary output directory

    Returns
    -------
    run : subprocess.CompletedProcess
        Contains successful run information
    output_dir : file directory
        Temporary output directory containing MCNP results
    """
    if card_params:
        card = card.format(**card_params)

    args = []

    # create temp folder
    if outdir is None:
        output_dir = tempfile.mkdtemp()
    else:
        output_dir = outdir
    with open(output_dir + "\\input.i", "w") as f:
        f.write(card)

    args.append("i=input.i")

    if extra_args:
        for arg, val in extra_args:
            args.append("{}={}".format(arg, val))

    args.append("tasks {}".format(cores))

    if cores > 1:
        mcnp_exe = ["mcnp6.mpi.exe"]
    else:
        mcnp_exe = ["mcnp6.exe"]

    # mcnp doesn't use errorcodes or stderr, so Popen doesnt add features
    # stick with simpler check_output and parse stdout
    run = subprocess.run(
        mcnp_exe + args, shell=True, cwd=output_dir, capture_output=True, text=True
    )

    try:
        run.check_returncode()
    except subprocess.CalledProcessError as error:
        print("stderr : ", run.stderr)
        raise error

    # check for errors in stdout
    stdout_str = str(run.stdout)
    if "bad trouble" in stdout_str or "fatal error" in stdout_str:
        print("run.args : ", run.args)
        print("run.stdout : \n", run.stdout)

        raise RuntimeError("Error in MCNP output")

    try:
        yield (run, output_dir)
    finally:
        if clean:
            clean_directory(output_dir)


def run_ptrac_repeat(
    ptrac_function, n_events_per_run, n_runs, outdir=None, clean=False
):

    if not os.path.isdir(outdir):
        os.makedirs(outdir, exist_ok=True)

    if clean:
        clean_directory(outdir)
        os.mkdir(outdir)

    for i in range(n_runs):
        time_start = time.time()

        ptrac_card = ptrac_function(n_events_per_run)

        with run_mcnp(ptrac_card, cores=4, clean=False) as (run_i, outdir_i):
            endrun_time = time.time() - time_start
            minutes = int(endrun_time / 60)
            seconds = int(endrun_time % 60)

            shutil.copy(outdir_i + "\\ptrac", outdir + f"\\ptrac_{i}")

    print(f"Files written to {str(outdir)}")
