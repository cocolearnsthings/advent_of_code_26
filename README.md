# Advent of Code 2026 · C++20

Start with **Day 00, the sleigh altimeter**. It's a short practice puzzle. All your
edits go in [solution.cpp](day00/src/solution.cpp). The [C++ field guide](cpp.md)
explains the syntax using Python and Java equivalents.

## Set up a new machine

From the repository root, run this once.

```sh
./setup.sh
```

The script reuses installed tools, then rebuilds Day 00 and runs the six
warm-up tests. It's safe to rerun.

- **macOS** · If Apple's [Command Line Tools](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools/)
  are missing, click **Install** in the dialog, wait for it to finish, then
  rerun `./setup.sh`. If you need Git to clone the repo first, run
  `xcode-select --install` in Terminal before cloning. Homebrew is optional.
- **Ubuntu or Debian** · If tools are missing, the script runs `apt-get update`
  and `apt-get install clang build-essential` using `sudo` when needed.

## Run the starter

```sh
make run
make test
```

The starter prints `1` and passes six cases. Make recompiles when you edit the
source. To try a different flight, run `make build` and then
`printf '3 -5 4\n' | ./build/day00`.

## Day 00 · The sleigh altimeter

Your sleigh starts at altitude **0**. Each signed integer changes its altitude
by that amount. The sample flight looks like this.

| Move | Start | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Change | | +4 | −1 | +3 | −6 | −2 | +3 |
| Altitude | 0 | 4 | 3 | 6 | 0 | −2 | 1 |

**Warm-up** · Read `final_altitude` and predict the result for `3 -5 4`.
Then run it. Try changing `int change` in the range-based loop to `auto change`
and rerun `make test`. What type did the compiler infer?

**Part 1** · What's the highest altitude reached, including the start?

1. Above `main`, write `long long highest_altitude(const std::vector<int>& changes)`.
   Use the warm-up as a pattern. Keep track of the current altitude and the best
   one so far. What should happen if every move goes down?
2. In `main`, copy the `std::cout` line below itself and call your new function on
   the second line. Keep the original output.
3. Run `make part1`. The sample should print `1` and `6` on separate lines.

**Part 2** · Which move first took the sleigh **strictly below** zero?

1. Add `int first_below_ground(const std::vector<int>& changes)` above `main`.
   Count moves from **1**. Return **0** if the sleigh never goes below zero.
   Try a range-based loop with a counter and an early `return`.
2. Print the result on a third line. Run `make part2` to check all three answers.
   The sample reaches zero on move 4 and goes below it on move **5**.

Input consists of at most a million whitespace-separated 32-bit signed integers.
An empty flight gives three zeros. Use `long long` for altitudes. Two large
climbs can already overflow an `int`.

## Debugging

In VS Code, press **Cmd+Shift+B** to build and run the sample. The recommended
**clangd** extension adds completions and compiler diagnostics. The terminal
commands work without extensions.

To watch each move, add this line just after `altitude += change;` and run
`make run`. The tests read standard output, so diagnostic messages on
`std::cerr` won't change your answers.

```cpp
std::cerr << "move by " << change << ", now at " << altitude << '\n';
```

## Starting a puzzle day

1. Create the folder and copy the starter while the destination is new.

   ```sh
   mkdir -p day01/src
   cp -n day00/src/solution.cpp day01/src/solution.cpp
   touch day01/example.txt
   ```

2. Paste the sample into `day01/example.txt`. Replace the sleigh functions,
   output and input parsing as needed. Run `make run DAY=day01`.
3. Save personal input in `day01/input.txt` and run
   `make run DAY=day01 INPUT=day01/input.txt`. Git ignores files named `input.txt`.
   The tests and editor build task here are for Day 00.

## Files

| Path | Purpose |
| --- | --- |
| `day00/src/solution.cpp` | Working example and your two functions |
| `day00/example.txt` | Sample flight |
| `day00/tests/test_solution.sh` | Feeds the executable six flights and checks its output by stage |
| `cpp.md` | C++ syntax and common surprises for Python and Java developers |
| `setup.sh` | Install missing build tools and verify the starter |
| `Makefile` | Build, run and test commands |
| `compile_flags.txt` | Language version and warnings shared by Clang and clangd |
| `.clang-format` | C++ formatting rules for clangd and `xcrun clang-format` |
| `.vscode/extensions.json` | Recommended editor extensions |
| `.vscode/tasks.json` | Day 00 build and run task |
| `.gitignore` | Excludes builds, personal inputs and local environment files |
