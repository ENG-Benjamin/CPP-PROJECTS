CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = library
SRCS = main.cpp Library.cpp Book.cpp Patron.cpp Transaction.cpp input.cpp ui.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
