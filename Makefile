CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

TARGET = student_calc
SOURCES = main.cpp Person.cpp
HEADERS = Person.h FileGenerator.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
