CXX := clang++ # C++ compiler that turns C++ source code into executable program; clang is for C
DAY ?= day00
PROGRAM := build/$(DAY)
TEST_PROGRAM := build/$(DAY)-tests
# wildcard lists the files that match a pattern; filter-out removes main.cpp from that list.
# main.cpp stays out of SOURCES because the test program has its own main().
# common/ holds the functions that all days share.
SOURCES := $(filter-out $(DAY)/src/main.cpp,$(wildcard $(DAY)/src/*.cpp)) $(wildcard common/*.cpp)
HEADERS := $(wildcard $(DAY)/src/*.hpp) $(wildcard common/*.hpp)
SHARED := $(SOURCES) $(HEADERS) compile_flags.txt Makefile

.PHONY: run build test part1 part2

run: $(PROGRAM) # target: dependencies
	@$(PROGRAM) # command to run

build: $(PROGRAM)

$(PROGRAM): $(SHARED) $(DAY)/src/main.cpp
	@mkdir -p build # @ suppresses output on std
	$(CXX) @compile_flags.txt -g -O0 $(SOURCES) $(DAY)/src/main.cpp -o $@
# -g Include debugging information
# -O0 Disable compiler optimisations for easier debugging
# $(SOURCES) expands to each .cpp file in src/ other than main.cpp, and each .cpp file in common/
# -o Specify the output filename
# $@ current target name

test part1 part2: $(TEST_PROGRAM) # 3 targets
	@$(TEST_PROGRAM) $@

$(TEST_PROGRAM): $(SHARED) $(DAY)/tests/test_solution.cpp
	@mkdir -p build
	$(CXX) @compile_flags.txt -g -O0 -UNDEBUG $(SOURCES) $(DAY)/tests/test_solution.cpp -o $@
