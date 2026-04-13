# Installation Instructions for mcnpy

## Quick Start

For most users with Python 3.8+ and a C++ compiler already installed:

```bash
pip install ./mcnpy
```

## Detailed Installation Instructions

### Prerequisites

Before installing mcnpy, ensure you have:

1. **Python 3.8 or later**
   ```bash
   python --version  # Should show 3.8 or higher
   ```

2. **C++ Compiler with C++20 support**
3. **CMake 3.15 or later**
4. **HDF5 library**

### Platform-Specific Setup

#### Windows

1. **Install Visual Studio Build Tools**
   - Download from: https://visualstudio.microsoft.com/downloads/
   - Select "Desktop development with C++" workload
   - Or install via: `winget install Microsoft.VisualStudio.2022.BuildTools`

2. **Install HDF5**
   ```powershell
   # Using Chocolatey (recommended)
   choco install hdf5
   
   # Or download from: https://www.hdfgroup.org/downloads/hdf5/
   ```

3. **Install mcnpy**
   ```powershell
   pip install mcnpy
   ```

#### Linux (Ubuntu/Debian)

1. **Install build tools and dependencies**
   ```bash
   sudo apt-get update
   sudo apt-get install -y \
       build-essential \
       cmake \
       libhdf5-dev \
       python3-dev \
       python3-pip
   ```

2. **Install mcnpy**
   ```bash
   pip install mcnpy
   ```

#### Linux (RHEL/CentOS/Fedora)

1. **Install build tools and dependencies**
   ```bash
   sudo yum install -y \
       gcc-c++ \
       cmake \
       hdf5-devel \
       python3-devel \
       python3-pip
   ```

2. **Install mcnpy**
   ```bash
   pip install mcnpy
   ```

#### macOS

1. **Install Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **Install dependencies via Homebrew**
   ```bash
   brew install cmake hdf5
   ```

3. **Install mcnpy**
   ```bash
   pip install mcnpy
   ```

### Installation from Source

If you need to install from source (for development or if wheels aren't available):

1. **Clone the repository**
   ```bash
   git clone https://github.com/sandialabs/mcnpy.git
   cd mcnpy
   ```

2. **Install build dependencies**
   ```bash
   pip install scikit-build-core pybind11 build
   ```

3. **Build and install**
   
   **Option A: Development installation (editable)**
   ```bash
   pip install -e .
   ```
   
   **Option B: Build wheel and install**
   ```bash
   python -m build
   pip install dist/mcnpy-*.whl
   ```
   
   **Option C: Direct installation**
   ```bash
   pip install .
   ```

### Verification

After installation, verify it works:

```python
python -c "import mcnpy; print('mcnpy installed successfully!')"
```

Test the GUI command:
```bash
pgraph_gui --help
```

### Troubleshooting

#### HDF5 Not Found

**Windows:**
- Ensure HDF5 is in your PATH
- Set environment variable: `set HDF5_DIR=C:\Program Files\HDF_Group\HDF5\1.x.x\cmake`

**Linux/macOS:**
- Install development headers: `libhdf5-dev` (Debian/Ubuntu) or `hdf5-devel` (RHEL/CentOS)
- Set PKG_CONFIG_PATH if needed: `export PKG_CONFIG_PATH=/usr/local/lib/pkgconfig:$PKG_CONFIG_PATH`

#### Compiler Not Found

**Windows:**
- Ensure Visual Studio Build Tools are installed
- Run from "Developer Command Prompt for VS"

**Linux:**
- Install: `sudo apt-get install build-essential` (Ubuntu/Debian)
- Or: `sudo yum groupinstall "Development Tools"` (RHEL/CentOS)

#### Build Fails with "C++20 features not available"

Ensure you have a modern compiler:
- GCC 10+ or Clang 12+ (Linux)
- Visual Studio 2019+ (Windows)
- Xcode 12+ (macOS)

### Uninstallation

```bash
pip uninstall mcnpy
```