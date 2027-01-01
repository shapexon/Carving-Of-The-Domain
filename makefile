CXXFLAGS = -g -Wall -Wextra -pedantic -MMD -MP -Isrc -std=c++17
#-Werror add back later
CXX = g++
TARGET = CarvingOfTheDomain
SRCS = $(shell find src -name '*.cpp')
OBJS = $(SRCS:src/%.cpp=build/%.o)
DEPS = $(OBJS:.o=.d)

# External:
CXXFLAGS += $(shell pkg-config --cflags sdl3) $(shell pkg-config --cflags nlohmann_json)
LINKING = $(shell pkg-config --libs sdl3) $(shell pkg-config --libs nlohmann_json)

#future
#CXXFLAGS += $(shell pkg-config --cflags newlibrary)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LINKING)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean: 
	rm -rf build $(TARGET)

-include $(DEPS)

.PHONY: all clean

