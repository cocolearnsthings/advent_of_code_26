# Advent of Code 2026 · C++20

Writing code by hand feels like the equivalent of touching grass in Dec 2026.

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
make test DAY=day00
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

## Debugging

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