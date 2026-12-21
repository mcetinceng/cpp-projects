CXX = g++
CXXFLAGS = -O2 -std=c++11 -Wall -Wextra
TARGET = RailYard
SRCS = $(wildcard *.cpp)
HDRS = $(wildcard *.h)

TEST_DIR ?= tests
BENCH_DIR ?= benchmarks

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

# Memory leak check (requires valgrind on Linux/WSL):
#   make mem INPUT=tests/inputs/t1_basic.txt
mem: $(TARGET)
	valgrind --leak-check=full --track-origins=yes ./$(TARGET) $(INPUT)

# Run simulator tests against expected outputs
test: $(TARGET)
	@for f in $(TEST_DIR)/inputs/*.txt; do \
		name=$$(basename $$f); \
		if ./$(TARGET) $$f | diff -q - $(TEST_DIR)/outputs/$$name > /dev/null; \
		then echo "PASS $$name"; else echo "FAIL $$name"; fi; \
	done

# Verify greedy planner outputs against expected plans
greedy: $(TARGET)
	@for f in $(BENCH_DIR)/greedy_plans/*.txt; do \
		name=$$(basename $$f); \
		if ./$(TARGET) --greedy $(BENCH_DIR)/$$name | diff -q - $$f > /dev/null; \
		then echo "PASS $$name"; else echo "FAIL $$name"; fi; \
	done

# Benchmark planTrain on main and long instances and verify move validity
benchmark: $(TARGET)
	@for l in main long; do total=0; for f in $(BENCH_DIR)/$$l*.txt; do \
		./$(TARGET) --plan $$f > plan.tmp; cat $$f plan.tmp > full.tmp; \
		last=$$(./$(TARGET) full.tmp | tail -n 1); errors=$$(./$(TARGET) full.tmp | grep -c '^Error'); \
		case "$$last" in \
			"Train assembled in "*) if [ $$errors -eq 0 ]; then m=$$(echo $$last | awk '{print $$4}'); \
				total=$$((total + m)); echo "$$(basename $$f): $$m moves"; \
				else echo "$$(basename $$f): NOT VALID ($$errors illegal moves)"; fi;; \
			*) echo "$$(basename $$f): NOT SOLVED";; \
		esac; done; echo "TOTAL $$l: $$total"; done; rm -f plan.tmp full.tmp

clean:
	rm -f $(TARGET) $(TARGET).exe *.o plan.tmp full.tmp

.PHONY: all mem test greedy benchmark clean