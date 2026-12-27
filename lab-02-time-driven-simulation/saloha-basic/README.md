## Time Driven Simulation (TDS): slotted aloha protocol (basic version)

  Time driven simulation (TDS) example
  
  This is an initial version of the slotted aloha protocol (we call this version basic saloha). 
  
  This has the implementation of the protocol and has the traces to track the execution. But it does not gather statistics. A later version of this code will be a full version including the statistics. 
  We start now with this version to understand the protocol.

  Read the slides of the slotted aloha protocol specification included with the Practice material. This is the model implemented in the simulation.

  ## To compile and run with Visual Studio code
  
  The files inside the folder .vscode need updates to run in your computer.

  1.- Update the compiler (gcc, gdb, MSYS2_PATH) path inside the settings.json, and launch.json according to where you have the c installed.

  2.- The program arguments are specified in the file launch.json. Change the args to adjust the run to the desired filenames (and path folder of these files). Right now the arguments are ./log/in-ref ./log/out. This means the current program arguments assume the in file (in-ref) is in the log folder and it provides the output of the program in the out file in this same log folder. Change as you prefer to have the in and out files.
  
  3.- The other files in .vscode do not need any change

  When the code is compiled it creates a saloha-basic.exe file (inside the build folder), and as mentioned, the input and output files are where the launch.json arguments indicate.

  ## Running in terminal

  The code provides a make file (mymakefile) to compile in command line in a terminal. When compiled, the compilation files, and executable, are placed in mybuild folder. See inside mymakefile for how to use it.
  
  ## Notes

  The building folders (build or mybuild) should not be included/committed in github if you use a group github repository to share runs and updates.