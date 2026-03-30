#
# PROGRAM:    Assignment 8
# PROGRAMMER: your name
# LOGON ID:   your z-id
# DATE DUE:   due date of program
#
    
# Compiler variables
CXX = g++
CXXFLAGS = -Wall -Werror
        
# Rule to link object code files to create executable file
all: main

main: main.o
	$(CXX) $(CXXFLAGS) -o main $^

# Rules to compile source code file to object code
main.o: main.cpp
   
# Pseudo-target to remove object code and executable files
clean:
	rm -f main *.o
