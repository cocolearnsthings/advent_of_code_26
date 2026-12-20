# Advent of Code 2026 · C++20

Start with **Day 00, the sleigh altimeter**. Write your functions in
[solution.cpp](day00/src/solution.cpp) and print their results in
[main.cpp](day00/src/main.cpp). The [C++ field guide](cpp.md)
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

## VS Code

1. Open the repository root in VS Code (`code .` from the terminal).
2. Install the recommended [Microsoft C/C++ extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools)
   on each machine. If you miss the prompt, search Extensions for `@recommended`.
3. Press **Cmd+Shift+B** on macOS or **Ctrl+Shift+B** on Linux to build and run Day 00.

The workspace uses C++20 for IntelliSense and formats C++ files on save using
[`.clang-format`](.clang-format). Makefile recipes use literal tabs. The terminal
commands work without any editor extensions.

## Run the starter

```sh
make run DAY=day00
make part2
```

Day 00 prints `1`, `6` and `5` on separate lines. Make recompiles when you edit the
source. To try a different flight, edit `day00/example.txt` and run `make run` again.

Each program opens its own input file by a path relative to the repository root,
such as `day00/example.txt`. Start `make run` from the repository root so that
the path resolves.

## How the tests work

Both executables use the functions declared in [solution.hpp](day00/src/solution.hpp)
and defined in [solution.cpp](day00/src/solution.cpp). Each has its own `main()`.

- `make run` builds `build/day00` with [main.cpp](day00/src/main.cpp) and each other
  `.cpp` file in `day00/src/`. The program reads the sample file and prints your answers.
- `make test` builds `build/day00-tests` with [test_solution.cpp](day00/tests/test_solution.cpp)
  and calls `final_altitude` directly. Try adding a case inside `test_final_altitude()`.

```cpp
assert(final_altitude({3, -5, 4}) == 2);
```

`assert` comes from `<cassert>`. If the condition is false, the test program
stops and reports the expression and line number. The Makefile uses `-UNDEBUG`
to keep assertions enabled. Run `make run` to check your printed output separately.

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

`highest_altitude` tracks the current altitude and the best one so far.
What should happen if every move goes down? Run `make part1` to check the
warm-up and Part 1.

**Part 2** · Which move first took the sleigh **strictly below** zero?

`first_below_ground` counts moves from **1** and returns **0** if the sleigh
never goes below zero. The sample reaches zero on move 4 and goes below it
on move **5**. Run `make part2` to check all three functions.

Input consists of at most a million whitespace-separated 32-bit signed integers.
An empty flight gives three zeros. Use `long long` for altitudes. Two large
climbs can already overflow an `int`.

## Debugging

To watch each move, add this line just after `altitude += change;` and run
`make run`. Messages on `std::cerr` stay separate from answers on `std::cout`.

```cpp
std::cerr << "move by " << change << ", now at " << altitude << '\n';
```

To stop the program on a line and examine the variables, use the VS Code debugger.

1. Install the recommended CodeLLDB extension.
2. Click to the left of a line number to set a breakpoint.
3. Keep a file of the day open, such as `day01/src/solution.cpp`. The debugger uses the
   day of the open file.
4. In the Run and Debug panel, select `Debug the day of the open file` to debug `main.cpp`,
   or `Debug the tests of the day of the open file` to debug `test_solution.cpp`.
   Press `F5`. VS Code builds the day and stops on your breakpoint.
5. Press `F10` to step over a line, `F11` to step into a function, and `F5` to continue.

For the watch panel to work, prefix with `/nat` and do not use `;` as the watcher takes expressions:
```cpp
/nat distance_between(current, next)
```
## Starting a puzzle day

1. Create the folder and copy the starter while the destination is new.

   ```sh
   mkdir -p day01/src day01/tests
   cp -n day00/src/solution.hpp day00/src/solution.cpp day00/src/main.cpp day01/src/
   cp -n day00/tests/test_solution.cpp day01/tests/
   touch day01/example.txt
   ```

2. Paste the sample into `day01/example.txt`. Update the declarations, functions,
   input parsing and tests for the puzzle. Run `make run DAY=day01` and
   `make test DAY=day01`.
3. Save personal input in `day01/input.txt`, open that file in `main.cpp`, and run
   `make run DAY=day01`. Git ignores files named `input.txt`.
   The editor build task and the debugger use the day of the open file.

## Files

| Path | Purpose |
| --- | --- |
| `day00/src/solution.hpp` | Function declarations shared by the program and tests |
| `day00/src/solution.cpp` | Working example and your two functions |
| `day00/src/main.cpp` | Read moves and print answers |
| `day00/example.txt` | Sample flight |
| `day00/tests/test_solution.cpp` | Six assertions per function, grouped by stage |
| `common/input.hpp` | Declarations of the input functions that all days share |
| `common/input.cpp` | Read the lines of a file and trim whitespace |
| `cpp.md` | C++ syntax and common surprises for Python and Java developers |
| `setup.sh` | Install missing build tools and verify the starter |
| `Makefile` | Build, run and test commands |
| `compile_flags.txt` | Language version, include path and compiler warnings for Clang |
| `.clang-format` | C++ formatting rules for VS Code and clang-format |
| `.vscode/extensions.json` | Recommended C/C++ and CodeLLDB extensions |
| `.vscode/settings.json` | C++20 IntelliSense, format on save and Makefile tabs |
| `.vscode/tasks.json` | Build and run task and debug build tasks for the day of the open file |
| `.vscode/launch.json` | Debugger configurations for the program and the tests of the day of the open file |
| `.gitignore` | Excludes builds, personal inputs and local environment files |
