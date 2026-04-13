# mcnpy

A Python library for MCNP particle tracking analysis with C++ performance via pybind11.

## Features

- High-performance C++ core for particle tracking analysis
- Python bindings via pybind11
- HDF5 file support for data storage
- Graph-based analysis tools
- GUI interface via `pgraph_gui` command

## Requirements

- Python >= 3.8
- C++ compiler with C++20 support
- CMake >= 3.15
- HDF5 library

### Platform-Specific Requirements

**Windows:**
- Visual Studio Build Tools: 
   - Download from: https://aka.ms/vs/17/release/vs_buildtools.exe
   - Or install via: `winget install Microsoft.VisualStudio.2022.BuildTools`
- HDF5 can be installed via: `choco install hdf5`


**Linux:**
- GCC 10+ or Clang 12+
- Install HDF5: `sudo apt-get install libhdf5-dev` (Ubuntu/Debian) or `sudo yum install hdf5-devel` (RHEL/CentOS)

**macOS:**
- Xcode Command Line Tools
- Install HDF5: `brew install hdf5`

## Installation

### From Source

```bash
# Clone the repository
git clone https://github.com/sandialabs/mcnpy.git
cd mcnpy

pip install ./mcnpy
```

## Usage

### Python API

```python
import mcnpy

p = mcnpy.Ptrac(r"ptrac_output.h5")

# get data directly from hdf5
p.record_log[5]
p.collision[10]

# access history by index
history = p[10]

# iterate over events
for event in history:
   print(event)
   # get event information
   x = event.x
   time = event.time

# convert History to a Graph to piece together event structure
graph = history.as_graph()

# each event now also has index to parent event, and to children events
for (event, parent, children) in graph:
   print(event, parent, children)
```

See script/create_graph.ipynb for full usage example

### GUI Ptrac Graph Viewer

After installation, run the GUI:

```bash
pgraph_gui <ptrac filename>
```

## Development

### Project Structure

```
mcnpy/
├── src/
│   ├── core/          # C++ core library
│   ├── bindings/      # pybind11 bindings
│   └── mcnpy/         # Python package
├── CMakeLists.txt     # CMake build configuration
└── pyproject.toml     # Python package metadata
```

## License

BSD 3-Clause License - see LICENSE file for details.

## Authors

- Aaron Nowack (anowack@sandia.gov)

## Trusted Committers

- Aaron Nowack (anowack@sandia.gov)

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.