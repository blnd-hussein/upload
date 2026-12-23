CXXFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I. -MMD -MP
LDLIBS   += -lcurl

TARGET := bin/upload
SRCS   := $(wildcard src/*.cpp)
OBJS   := $(SRCS:src/%.cpp=build/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS) | bin
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) -std=c++17 $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

bin build:
	mkdir -p $@

clean:
	rm -rf bin build

# Rebuild objects when a header changes
-include $(OBJS:.o=.d)
