#!/bin/bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

set -e
set -u
set -o pipefail

opt=0

while getopts 'dsl' OPTION
do
    case "$OPTION" in
        d)
            opt=1
            ;;
        s)
            opt=2
            ;;
        p)
            opt=3
            ;;
    esac
done

cd $SCRIPT_DIR/3rdParty/flowCutter
make -j DEBUG=$opt

cd $SCRIPT_DIR/3rdParty/glucose-3.0/core/
make libst       
mv lib_static.a lib_glucose.a

cd $SCRIPT_DIR/3rdParty/bipe/
./build.sh -s    

cd $SCRIPT_DIR
mkdir -p build
cd build
cmake -GNinja .. -DBUILD_MODE=$opt 
ninja

# make a library of everything.
# flowCutter-only build: PaToH is non-free/binary-only (no arm64 macOS lib), so
# ../3rdParty/patoh/libpatoh.a is replaced by a compiled stub (../patoh_stub.cpp)
# that satisfies the link but aborts if the PaToH partitioner is ever selected.
c++ -std=c++20 -O2 -I.. -c ../patoh_stub.cpp -o patoh_stub.o
mv libd4.a libd4tmp.a
if [ "$(uname)" = "Darwin" ]; then
    libtool -static -o libd4.a libd4tmp.a ../3rdParty/flowCutter/libflowCutter.a patoh_stub.o ../3rdParty/glucose-3.0/core/lib_glucose.a ../3rdParty/bipe/build/libbipe.a
else
    ar cqT libd4.a libd4tmp.a ../3rdParty/flowCutter/libflowCutter.a patoh_stub.o ../3rdParty/glucose-3.0/core/lib_glucose.a ../3rdParty/bipe/build/libbipe.a && printf 'create libd4.a\naddlib libd4.a\nsave\nend\n' | ar -M
fi
rm -f libd4tmp.a
