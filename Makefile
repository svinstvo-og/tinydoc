CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

SRCS := src/main.cpp src/parser.cpp src/extractor.cpp src/generator.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := tinydoc

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

src/main.o:      src/models.h src/extractor.h src/generator.h
src/parser.o:    src/models.h src/parser.h
src/extractor.o: src/models.h src/parser.h src/extractor.h
src/generator.o: src/models.h src/generator.h

clean:
	rm -f $(OBJS) $(TARGET)
