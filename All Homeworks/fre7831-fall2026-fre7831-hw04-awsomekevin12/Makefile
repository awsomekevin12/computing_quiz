CXX = g++
CXXFLAGS = -Wall -ggdb3 -std=c++14 -pthread
LIBS = -pthread

TARGET = HW4
SOURCES = HW4_NonMapReduceVersion.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)
