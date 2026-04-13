# Contributing to mcnpy

Thank you for your interest in contributing to mcnpy!

## Development Setup

1. **Fork and clone the repository**
   ```bash
   git clone https://github.com/sandialabs/mcnpy.git
   cd mcnpy
   ```

2. **Create a virtual environment**
   ```bash
   python -m venv .venv
   source .venv/bin/activate  # On Windows: .venv\Scripts\activate
   ```

3. **Install in development mode**
   ```bash
   pip install -e ".[dev]"
   ```

## Building the Project

### Quick Build
```bash
pip install -e . --no-build-isolation -v
```

### Clean Build
```bash
rm -rf build/ dist/ _skbuild/  # On Windows: Remove-Item -Recurse -Force build, dist, _skbuild
pip install -e . --no-build-isolation -v
```

### Build Wheel
```bash
python -m build
```

## Code Style

### Python Code
- Follow PEP 8 style guidelines
- Use `black` for formatting: `black src/mcnpy/`
- Use `flake8` for linting: `flake8 src/mcnpy/`
- Add type hints where possible

### C++ Code
- Follow C++20 standards
- Use `.clang-format` for consistent formatting
- Keep header files (.h/.hpp) clean and well-documented

## Testing

### Run Tests
```bash
pytest tests/
```

### Run Tests with Coverage
```bash
pytest --cov=mcnpy tests/
```

## Making Changes

1. **Create a new branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes**
   - Write clear, concise commit messages
   - Add tests for new functionality
   - Update documentation as needed

3. **Test your changes**
   ```bash
   pytest tests/
   ```

4. **Commit and push**
   ```bash
   git add .
   git commit -m "Add feature: description"
   git push origin feature/your-feature-name
   ```

5. **Create a Pull Request**
   - Go to Gitlab and create a PR from your branch
   - Describe your changes clearly
   - Reference any related issues

## Project Structure

```
mcnpy/
├── src/
│   ├── core/              # C++ core library
│   │   ├── *.cpp         # Implementation files
│   │   └── *.h/*.hpp     # Header files
│   ├── bindings/          # pybind11 Python bindings
│   │   └── mcnpy.cpp     # Main binding file
│   └── mcnpy/             # Python package
│       ├── __init__.py
│       └── *.py          # Python modules
├── tests/                 # Test files
├── CMakeLists.txt        # CMake build configuration
├── pyproject.toml        # Python package metadata
└── README.md
```

## Adding New Features

### Adding C++ Functionality

1. Add implementation in `src/core/`
2. Expose to Python in `src/bindings/mcnpy.cpp`
3. Add Python wrapper/helper in `src/mcnpy/` if needed
4. Add tests
5. Update documentation

### Adding Python-Only Functionality

1. Add module in `src/mcnpy/`
2. Import in `src/mcnpy/__init__.py` if needed
3. Add tests
4. Update documentation

## Documentation

- Update README.md for user-facing changes
- Add docstrings to all public functions/classes
- Update INSTALL.md if installation process changes

## Release Process

1. Update version in `pyproject.toml`
2. Update CHANGELOG.md (if exists)
3. Create a git tag: `git tag v0.0.2`
4. Push tag: `git push origin v0.0.2`
5. Build and upload to PyPI (maintainers only)

## Questions?

Feel free to open an issue for questions or discussions!