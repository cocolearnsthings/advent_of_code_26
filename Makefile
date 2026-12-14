CXX := clang++ # C++ compiler that turns C++ source code into executable program; clang is for C
DAY ?= day00
INPUT ?= $(DAY)/example.txt
PROGRAM := build/$(DAY)

.PHONY: run build test part1 part2

run: $(PROGRAM) # target: dependencies
	@$(PROGRAM) < "$(INPUT)" # command to run

build: $(PROGRAM)

$(PROGRAM): $(DAY)/src/solution.cpp compile_flags.txt Makefile # these are all dependencies
	@mkdir -p build # @ suppresses output on std
	$(CXX) @compile_flags.txt -g -O0 $< -o $@
# -g Include debugging information
# -O0 Disable compiler optimisations for easier debugging
# $< means First dependency, expanded as day00/src/solution.cpp
# -o Specify the output filename
# $@ current target name

test part1 part2: $(PROGRAM) # 3 targets
	@sh $(DAY)/tests/test_solution.sh $(PROGRAM) $@
