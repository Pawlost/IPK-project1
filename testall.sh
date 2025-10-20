#!/bin/sh

#make

#different process: ipkpd -h 127.2.3.10 -m tcp -p 2030
#different process: ipkpd -h 127.2.3.50 -m udp -p 2035


# Basic
echo "---TCP---"
echo ""
echo "INPUT:"
echo "$(cat < ./tests/textCommands/in)"  

./ipkcpc -h 127.2.3.1 -m tcp -p 2040 < ./tests/textCommands/in > ./tests/tmp/result1

echo ""
echo "OUTPUT:"
echo "$(diff -y ./tests/textCommands/out ./tests/tmp/result1)"
echo ""
echo "$(diff -s ./tests/textCommands/out ./tests/tmp/result1)"
echo ""

echo "---UDP---"
echo ""
echo "INPUT:"
echo "$(cat < ./tests/binaryCommands/in)"  

./ipkcpc -h 127.2.3.50 -m udp -p 2035 < ./tests/binaryCommands/in > ./tests/tmp/result2

echo ""
echo "OUTPUT:"
echo "$(diff -y ./tests/binaryCommands/out ./tests/tmp/result2)"
echo ""
echo "$(diff -s ./tests/binaryCommands/out ./tests/tmp/result2)"


#valgrind --tool=memcheck --leak-check=yes ./ipkcpc -h 127.2.3.1 -m tcp -p 2040 < ./tests/textCommands/in 

# Interrupt

# Valgrind
#valgrind --tool=memcheck --leak-check=yes ./ipkcpc -h 1.2.3.4 -m udp -p 2024 < ./tests/textCommands/in >  ./tests/tmp/result2