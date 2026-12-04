mkdir -p build
# Mac/Linux build
echo "Compiling for host platform..."
gcc gadget.c -o build/gadget
# Test cc65 build
if [ -x "$(command -v cl65)" ]; then
    echo "Compiling for Commodore 64..."
    cl65 gadget.c -o build/gadget-c64.prg
fi