#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -IBuildData -ISource/TitanicMobile/Public Source/TitanicMobile/Private/ShipCore.cpp Tests/core.cpp -o BuildData/check
BuildData/check BuildData/Motion.txt
