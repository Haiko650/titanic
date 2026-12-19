#!/usr/bin/env bash
# Requires the exported BuildData, glslang, SPIRV-Cross, EGL, Python and a C++20 compiler.
set -euo pipefail
cd "$(dirname "$0")/.."
bash Tests/shaders.sh
"${CXX:-c++}" -std=c++20 -O2 -IBuildData -ISource/TitanicMobile/Public \
  Source/TitanicMobile/Private/ShipCore.cpp Tests/selection.cpp -o BuildData/selection
python3 Tests/preview.py "$@"
