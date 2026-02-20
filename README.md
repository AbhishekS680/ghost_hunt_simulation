# Owner:

Abhishek Sinha

# Ghost Hunt Simulation

This C program is inspired by a game called "Phasmophobia". This program creates a multi-threaded simulation where hunters are exploring a house looking for a ghost. Both the hunters and the ghost can move room to room, and the goal for the hunters is to figure out the ghosts' identity, while the ghost's goal is to make the hunters leave the house. To create the multi-threaded simulation, I had to use threads (creates multiple-mini programs) and semaphores (makes threads wait) in order to create the simulation safely.

## Building and Running

1. Open a terminal and go to the directory containing the source files
2. Since we have a Makefile, use the command 'make' to compile all files.
3. If no errors appear on the terminal, then you know it worked
4. From the same directory, run the executable using this command: './hunt'
5. Once it's running, just follow the program instructions!
6. When you're done, use 'make clean' to remove the .o files and the generated log files.
# ghost_hunt_simulation
