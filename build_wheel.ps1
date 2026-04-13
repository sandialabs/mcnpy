# 1. Clean old builds
Remove-Item -Recurse -Force dist, _skbuild -ErrorAction SilentlyContinue

# 2. Build the wheel
# This creates a wheel containing ONLY your code + mcnpy_core.dll
pip wheel . -w dist --no-deps -v