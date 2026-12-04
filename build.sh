mkdir -p build
# Mac builds
if [ -x "$(command -v clang)" ]; then
    # ARM build
    echo "Compiling for arm64 macOS..."
    clang -arch arm64 -mmacosx-version-min=11.0 gadget.c -o build/gadget-macos-arm64
    # x86_64 build
    echo "Compiling for x86_64 macOS..."
    clang -arch x86_64 -mmacosx-version-min=10.6 gadget.c -o build/gadget-macos-amd64
    # Combine builds
    lipo -create build/gadget-macos-arm64 build/gadget-macos-amd64 -output build/gaget-macos-universal
else
    # Regular host platform build with gcc
    echo "Compiling for host platform..."
    gcc gadget.c -o build/gadget
fi
# Test cc65 build
if [ -x "$(command -v cl65)" ]; then
    echo "Compiling for Commodore 64..."
    cl65 gadget.c -o build/gadget-c64.prg
fi