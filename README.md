# Network Simulation and Modeling

Collaborative laboratory work from the Network Simulation and Modeling course in Telecommunications Engineering at Universitat Pompeu Fabra (UPF).

The projects focus on discrete-event and time-driven simulation, random-number generation, stochastic modeling, queueing systems, Slotted ALOHA, performance measurement and statistical validation.

## Projects and experiments

| Lab | Project | Contents |
| --- | --- | --- |
| 01 | [Event-driven simulation](lab-01-event-driven-simulation/FAST-CODE/) | C extension of a multi-cashier supermarket model with fast-cashier routing, event scheduling, FIFO queues, deterministic tests and seeded execution logs |
| 02 | [Time-driven simulation](lab-02-time-driven-simulation/) | Basic Slotted ALOHA simulator, execution trace, packet arrivals, queues, channel state, transmissions and collisions |
| 03 | [Random-number generation](lab-03-random-number-generation/rng/) | C program for pseudo-random number generation and verification using chi-square uniformity and correlation measures |
| 04 | [Random variates](lab-04-random-variates/) | Full Slotted ALOHA simulator and experimental traces examining exponential interarrival times, random-stream isolation and repeatability across contention-resolution algorithms |
| 05 | [Performance metrics](lab-05-performance-metrics/) | Packet measurements and a load sweep from 0.05 to 0.36, examining utilization, queue length and access delay using the full simulator |
| 06 | [Statistical validation](lab-06-statistical-validation/) | Simulation result tables, confidence-interval analysis, Python visualization and comparisons of contention-resolution algorithms |

## Event-driven simulation: fast cashiers

The extension models regular and express checkout lanes using an event agenda and FIFO queues. Customers may use fast lanes if they have at most ten products. The routing logic prioritizes an eligible idle cashier, then the eligible cashier with the shortest queue. The implementation records service times, customer flows and waiting times.

The project includes controlled scenario tests, assertions, seeded stochastic experiments and original logs. The supplied README describes the build and execution options.

### Build and test

From the repository root, with GCC and Make installed:

```bash
cd lab-01-event-driven-simulation
make -C FAST-CODE all q20
```

To run the focused verification, use a working copy because this target replaces its corresponding log:

```bash
make -C FAST-CODE check
```

The build and focused checks succeeded in a temporary Linux copy during portfolio preparation.

## Slotted ALOHA: basic and full simulators

The basic simulator models packet arrivals, station queues, transmissions, collisions and deterministic contention resolution. The full simulator supports deterministic, p-persistent, binary exponential backoff and optimal p-persistent contention resolution, with detailed performance statistics. The experiments examine offered load, channel utilization, queueing and access delay.

The analysis includes sample counts, warm-up periods, confidence intervals, Little's law, and theoretical M/D/1 comparisons at low load. Preliminary result tables include runs with missing or insufficient observations; they are retained as original experimental records, not presented as validated steady-state estimates.

### Build the simulators

Original course Makefiles, CMake files and source headers are retained. The three projects compiled successfully in a temporary Linux environment using direct GCC commands with the math library. The supplied Makefiles do not link that library on Linux, so use the following commands from the corresponding source-project directory without editing the original files:

```bash
# From lab-02-time-driven-simulation/saloha-basic
mkdir -p mybuild log
gcc -std=gnu11 src/*.c -lm -o mybuild/saloha-basic
./mybuild/saloha-basic log/in-ref log/new-output.txt
```

```bash
# From lab-03-random-number-generation/rng
mkdir -p mybuild log
gcc -std=gnu11 src/*.c -lm -o mybuild/rng
./mybuild/rng 30 10 1234
```

```bash
# From lab-04-random-variates/saloha-full
mkdir -p mybuild log
gcc -std=gnu11 src/*.c -lm -o mybuild/saloha
./mybuild/saloha log/in-ref log/new-output.txt
```

Reference Slotted ALOHA input files are kept from the supplied source projects. The sample commands are illustrative, not claims that they recreate every saved experiment. Use the original run parameters from the experiment output headers to investigate the corresponding scenarios.

### Mean access delay and utilization

![Mean access delay versus channel utilization with 95% confidence intervals](lab-06-statistical-validation/plots/q12-delay.png)

The original Python script reads the second-iteration results and plots the measured points satisfying its sample-count and accuracy checks. To regenerate the figure in a working copy (requires Python and Matplotlib):

```bash
python lab-06-statistical-validation/plots/plot_q12.py
```

The plotting script executed successfully during portfolio preparation.

## Technologies

- C (GCC, Make, CMake)
- Python (Matplotlib)
- Discrete-event simulation and time-driven simulation
- Queueing theory, stochastic processes and statistical analysis
- Slotted ALOHA and medium-access control

## Academic context and reproducibility

The C supermarket extension builds on the course-provided multi-cashier implementation by Dolors Sala and the simulation example in Jorba's textbook. The Slotted ALOHA and RNG source projects supplied with the coursework also contain course-provided code by Dolors Sala, with original attribution retained. They are included to document the simulation environment and support reproducibility, not presented as entirely student-authored implementations. Course code must only be redistributed with the appropriate permission.

All selected original source files, scripts, traces, spreadsheet and plot are unchanged. Identical duplicate execution logs have been consolidated: the Q20 random seed 1 and seed 56721 files are represented by their identical Q21 logs. The second-iteration statistics table is retained once, beside the script that reads it. Original reference input files are retained; course example output logs and editor-specific configurations are omitted. Full assignment questionnaires are not included. Other simulations have not been independently rerun.
