# Part VI contributors:
# ADRIÀ DE LA CRUZ (U232997)
# ALEJANDRO DEXEUS (U214563)
# RUT CABÚS (U215073)
# EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
# ANNA VILACÍS (U232826)

.PHONY: all q20 check clean

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
LDLIBS = -lm

all: mybuild/supermarket-fast

q20: mybuild/q20-scenarios

check: mybuild/check
	./mybuild/check log/q20-focused-checks.txt

mybuild/check: check.c src/sev.c src/cua.c src/agenda.c src/stochastic.c src/sev.h src/cua.h src/agenda.h
	mkdir -p mybuild log
	$(CC) $(CFLAGS) check.c src/cua.c src/agenda.c src/stochastic.c -o $@ $(LDLIBS)

mybuild/q20-scenarios: q20-scenarios.c src/sev.c src/cua.c src/agenda.c src/sev.h src/cua.h src/agenda.h
	mkdir -p mybuild log
	$(CC) $(CFLAGS) q20-scenarios.c src/cua.c src/agenda.c -o $@ $(LDLIBS)

mybuild/supermarket-fast: src/sev.c src/cua.c src/agenda.c src/stochastic.c src/sev.h src/cua.h src/agenda.h
	mkdir -p mybuild log
	$(CC) $(CFLAGS) src/sev.c src/cua.c src/agenda.c src/stochastic.c -o $@ $(LDLIBS)

clean:
	rm -rf -- mybuild
