#
//  Makefile
//  AI assignment2
//
//  Created by David Sovann on 17/10/2025.
//
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = backward_chaining
OBJS = main.o backward_chaining.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp backward_chaining.h
	$(CXX) $(CXXFLAGS) -c main.cpp

backward_chaining.o: backward_chaining.cpp backward_chaining.h
	$(CXX) $(CXXFLAGS) -c backward_chaining.cpp

clean:
	rm -f $(TARGET) $(OBJS)

test: $(TARGET)
	./$(TARGET)

.PHONY: clean test
