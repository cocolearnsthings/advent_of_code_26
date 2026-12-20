CXX := clang++ # C++ compiler that turns C++ source code into executable program; clang is for C
DAY ?= day00
# FILE is a path in a day folder, such as day02/src/solution.cpp. FILE selects the day of that file.
ifdef FILE
DAY := $(firstword $(subst /, ,$(FILE)))
endif
ifeq ($(wildcard $(DAY)/src/main.cpp),)
$(error '$(DAY)' is not a day folder, because $(DAY)/src/main.cpp does not exist. Set DAY to a day folder, such as DAY=day00, or set FILE to a file in a day folder)
endif
PROGRAM := build/$(DAY)
TEST_PROGRAM := build/$(DAY)-tests
# wildcard lists the files that match a pattern; filter-out removes main.cpp from that list.
# main.cpp stays out of SOURCES because the test program has its own main().
# common/ holds the functions that all days share.
SOURCES := $(filter-out $(DAY)/src/main.cpp,$(wildcard $(DAY)/src/*.cpp)) $(wildcard common/*.cpp)
HEADERS := $(wildcard $(DAY)/src/*.hpp) $(wildcard common/*.hpp)
SHARED := $(SOURCES) $(HEADERS) compile_flags.txt Makefile

.PHONY: run build debug debug-tests test part1 part2

run: $(PROGRAM) # target: dependencies
	@$(PROGRAM) # command to run

build: $(PROGRAM)

# build/debug and build/debug-tests are links to the programs of the last day that you built
# for the debugger. The debugger configuration starts these fixed paths.
debug: $(PROGRAM)
	@ln -sfn $(DAY) build/debug

debug-tests: $(TEST_PROGRAM)
	@ln -sfn $(DAY)-tests build/debug-tests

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
