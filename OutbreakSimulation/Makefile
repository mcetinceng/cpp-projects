CXX = g++
CXXFLAGS = -O2 -std=c++11 -Wall
OBJ_DIR = obj
BIN_DIR = bin
OUT_DIR = out

SRCS = $(wildcard *.cpp)
OBJS = $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(SRCS))
HEADERS = $(wildcard *.h)

TARGET = $(BIN_DIR)/outbreak
SCENARIO ?= tests/01_sample
SCENARIOS = tests/01_sample tests/02_network_and_quarantine tests/03_triage_and_impact

all: $(TARGET)

$(OBJ_DIR) $(BIN_DIR) $(OUT_DIR):
	mkdir -p $@

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

$(OBJ_DIR)/%.o: %.cpp $(HEADERS) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run a single scenario: make run SCENARIO=tests/01_sample
run: $(TARGET) | $(OUT_DIR)
	./$(TARGET) $(SCENARIO)/config.txt $(SCENARIO)/network.txt $(SCENARIO)/people.txt $(SCENARIO)/commands.txt \
		$(OUT_DIR)/log.txt $(OUT_DIR)/current_network.txt $(OUT_DIR)/current_triage.txt

# Run all scenarios and compare outputs against expected/
test: $(TARGET) | $(OUT_DIR)
	@for dir in $(SCENARIOS); do \
		name=$$(basename $$dir); \
		./$(TARGET) $$dir/config.txt $$dir/network.txt $$dir/people.txt $$dir/commands.txt \
			$(OUT_DIR)/log.txt $(OUT_DIR)/current_network.txt $(OUT_DIR)/current_triage.txt; \
		if diff -q $(OUT_DIR)/log.txt $$dir/expected/log.txt > /dev/null && \
		   diff -q $(OUT_DIR)/current_network.txt $$dir/expected/current_network.txt > /dev/null && \
		   diff -q $(OUT_DIR)/current_triage.txt $$dir/expected/current_triage.txt > /dev/null; \
		then echo "PASS $$name"; \
		else echo "FAIL $$name"; fi; \
	done

# Memory leak check (requires valgrind on Linux/WSL): make mem SCENARIO=tests/01_sample
mem: $(TARGET) | $(OUT_DIR)
	valgrind --leak-check=full --track-origins=yes ./$(TARGET) \
		$(SCENARIO)/config.txt $(SCENARIO)/network.txt $(SCENARIO)/people.txt $(SCENARIO)/commands.txt \
		$(OUT_DIR)/log.txt $(OUT_DIR)/current_network.txt $(OUT_DIR)/current_triage.txt

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) $(OUT_DIR)

.PHONY: all run test mem clean