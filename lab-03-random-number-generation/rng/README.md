## Program for the analysis and verification of the pseudo-random number generators 

  This code implements the mechanisms explain in theory to verify the goodness of random number generator.
  
 It does the analysis for two random libraries (rand and rand48). However the handout works with just one (rand). 
 
 The rand48 needs to install the rand48 library, not easy to find. 
 So right now it is not used. The process would be the same and we could see that having more bits per number 
 (higher computer resolution), it gets a correlation closer to 0, hence being a better RNG. 
 However, since the calculations are the same, just doing the evaluation for one is enough in this course.
  
 
  ## To compile and run with Visual Studio code
  
  The files inside the folder .vscode need updates to run in your computer.

  1.- Update the compiler (gcc, gdb, MSYS2_PATH) path inside the settings.json, and launch.json according to where you have the c installed.

  2.- The program usage is: <executable> <num_samples> <num_bins> <seed>. Specific example: ./build/rng.exe 30 10 1234. The program arguments are specified in the file tasks.json. The output of the run goes to a output file, specified in rng.h, named "out.txt" and it is put in the log folder. 
  
  3.- The other files in .vscode do not need any change

  When the code is compiled it creates a rng.exe file (inside the build folder), and as mentioned, the output file is where the rng.h indicates.

  ## Running in terminal

  The code provides a make file (mymakefile) to compile in command line in a terminal. When compiled, the compilation files, and executable, are placed in mybuild folder. See inside mymakefile for how to use it. In this case to run do: ./mybuild/rng.exe 30 10 1234
  
  ## Notes
  As the out filename specified now, there must be a log folder at the same level as src for the execution to work. Otherwise, it cannot create the log/out.txt.
  The building folders (build or mybuild) should not be included/committed in github if you use a group github repository to share runs and updates.