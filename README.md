# Verilog project

## Cricket scoreboard (C11)

`cricket_scoreboard.c` is a short, portable, dependency-free console cricket
scoreboard implemented as a beginner DSA project. It uses structs and arrays
for teams and players, tracks overs, runs, wickets, and striker rotation, and
validates the basic run and wicket inputs.

Build with any C11 compiler:

```text
cc -std=c11 -Wall -Wextra -pedantic cricket_scoreboard.c -o cricket_scoreboard
```

Run an interactive match:

```text
./cricket_scoreboard
```

Run the deterministic non-interactive sample (useful for checking a build):

```text
./cricket_scoreboard --demo
```

The original Verilog/image-watermarking work is not present in this checkout;
the scoreboard is intentionally kept as a focused standalone console program.
