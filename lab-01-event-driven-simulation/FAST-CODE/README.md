# Fast-cashier extension — Part VI

Contributors:

- ADRIÀ DE LA CRUZ (U232997)
- ALEJANDRO DEXEUS (U214563)
- RUT CABÚS (U215073)
- EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
- ANNA VILACÍS (U232826)

Based on the supplied supermarket-ncash code by Dolors Sala and Jorba Chapter 2, Section 2.3.3.

From `/home/kali/Desktop/SMX`, compile:

```sh
make -C FAST-CODE
```

Run one example with two total cashiers, including one fast cashier:

```sh
./FAST-CODE/mybuild/supermarket-fast 2 1 56721 FAST-CODE/log/q21-2total-1fast-seed56721.txt
```

Read its trace:

```sh
less FAST-CODE/log/q21-2total-1fast-seed56721.txt
```

Arguments are `TOTAL FAST [SEED [LOGFILE]]`. At least one regular cashier is required. Supply the log path when running from the workspace root; the default `log/dbg.txt` is relative to the current directory. Each run overwrites the specified log file. Seeded results depend on the platform's C `rand()` implementation.

`src/sev.c` implements the extension. `src/agenda.c`, `src/cua.c` and `src/stochastic.c` reuse the supplied modules with corrections. The original unrestricted routing helpers remain in the copied queue module for reference but the extension calls `choose_cashier` instead.

Optional focused verification:

```sh
make -C FAST-CODE check
```

To run the principal controlled case:

```sh
make -C FAST-CODE q20
./FAST-CODE/mybuild/q20-scenarios mixed FAST-CODE/log/q20-mixed.txt
```

The controlled driver substitutes exponential draws to exercise specific
branches; its logs are verification evidence rather than stochastic results
for Question 21. The production executable retains its normal random generator.

Question 21's results are recorded in the
execution logs and the report tables.

To remove generated executables before submission:

```sh
make -C FAST-CODE clean
```

The clean target preserves sources, documentation, C verification helpers and Q20/Q21 execution logs.
