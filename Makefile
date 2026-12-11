CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = evakuasi
SOURCE = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
