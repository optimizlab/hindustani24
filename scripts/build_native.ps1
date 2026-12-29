$ErrorActionPreference = "Stop"
Write-Host "Building Hindustani24 C++20 Native Engines..."
cmake -S "$PSScriptRoot\..\native" -B "$PSScriptRoot\..\native\build" -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DH24_BUILD_TESTS=ON
cmake --build "$PSScriptRoot\..\native\build"
ctest --test-dir "$PSScriptRoot\..\native\build" --output-on-failure
Write-Host "Hindustani24 C++20 Native Engines built and tested successfully."
