CXXFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I. -MMD -MP
LDLIBS   += -lcurl

PREFIX ?= /usr/local
BINDIR ?= $(PREFIX)/bin

TARGET := bin/upload
SRCS   := $(wildcard src/*.cpp)
OBJS   := $(SRCS:src/%.cpp=build/%.o)

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS) | bin
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) -std=c++17 $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

bin build:
	mkdir -p $@

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/upload

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/upload

clean:
	rm -rf bin build

# Rebuild objects when a header changes
-include $(OBJS:.o=.d)