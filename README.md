# vsomeip-HPC-Communication
IVI to Central HPC communication for diagnostics

# vsomeip SDV Demo
Simple SOME/IP client-server demo.

# To build and run:

mkdir build && cd build

cmake ..

make

export VSOMEIP_CONFIGURATION=../vsomeip.json

./server

./client
