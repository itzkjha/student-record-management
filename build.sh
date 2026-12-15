#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
CXX=${CXX:-clang++}
"$CXX" -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Iinclude src/main.cpp src/StudentList.cpp src/Input.cpp -o build/student-record-management
"$CXX" -std=c++17 -DCS305_TESTING -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Iinclude tests/test_main.cpp src/StudentList.cpp src/Input.cpp -o build/tests
./build/tests
if [ "${SANITIZE:-0}" = 1 ]; then
  "$CXX" -std=c++17 -DCS305_TESTING -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -Wall -Wextra -Wpedantic -Iinclude tests/test_main.cpp src/StudentList.cpp src/Input.cpp -o build/tests-sanitized
  ./build/tests-sanitized
fi
