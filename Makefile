# One C++ program per part: src/day01/part1.cpp, src/day01/part2.cpp
# make                Build every solution
# make day01          Run all solutions for day 01
# make run DAY=1 PART=2 INPUT=sample.txt
# make clean          Remove compiled solutions

ifeq ($(shell uname -s),Darwin)
CXX = xcrun --sdk macosx clang++
endif

CXXFLAGS ?= $(shell cat compile_flags.txt) -O2
DAY ?= 1
day := day$(if $(filter 1 2 3 4 5 6 7 8 9,$(DAY)),0)$(DAY)
sources := $(wildcard src/day*/*.cpp)
bins := $(patsubst src/%.cpp,build/%,$(sources))
selected := $(filter build/$(day)/$(if $(PART),part$(PART),%),$(bins))
INPUT ?= inputs/$(day).txt

.PHONY: all run clean
all: $(bins)

build/%: src/%.cpp compile_flags.txt Makefile
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP $< -o $@ $(LDFLAGS) $(LDLIBS)

day%:
	@$(MAKE) run DAY=$*

run: $(selected)
	@test -n "$(selected)" || { echo "No matching solution in src/$(day)/" >&2; exit 1; }
	@for program in $(selected); do \
		echo "== $${program#build/} =="; \
		"$$program" < "$(INPUT)" || exit 1; \
	done

clean:
	rm -rf build

-include $(addsuffix .d,$(bins))
