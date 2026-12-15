#!/usr/bin/env bash
# Run from any directory on Linux. Requires GCC or compatible C++17 compiler.
set -euo pipefail
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
flags=(-std=c++17 -Wall -Wextra -Werror -pedantic -pthread -DTEST)
for project in seat-booking parking-lot elevator lru-cache rate-limiter expense-sharing logging thread-pool message-queue memory-db mini-redis; do
    file="$project/main.cpp"
    if [[ -f "$project/tests.cpp" ]]; then file="$project/tests.cpp"; fi
    "${CXX:-g++}" "${flags[@]}" "$file" -o "$build/$project"
    timeout 20 "$build/$project"
    echo "PASS $project"
done
