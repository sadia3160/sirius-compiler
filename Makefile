CXX      := g++
LEX      := flex
YACC     := bison
CXXFLAGS := -std=c++17 -Wall -g -Ibuild -Isrc -Isrc/ast

BUILD_DIR := build
TARGET    := compiler.exe

all: $(TARGET)

$(TARGET): $(BUILD_DIR)/parser.tab.o $(BUILD_DIR)/lex.yy.o $(BUILD_DIR)/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/parser.tab.cpp $(BUILD_DIR)/parser.tab.hpp: src/parser/parser.y | $(BUILD_DIR)
	$(YACC) -d -o $(BUILD_DIR)/parser.tab.cpp $<

$(BUILD_DIR)/lex.yy.cpp: src/lexer/lexer.l $(BUILD_DIR)/parser.tab.hpp | $(BUILD_DIR)
	$(LEX) -o $@ $<

$(BUILD_DIR)/%.o: $(BUILD_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: src/main.cpp $(BUILD_DIR)/parser.tab.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
