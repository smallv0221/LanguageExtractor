CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -fPIC
LDFLAGS = -shared

TARGET = libextractor.so
SOURCES = extractor.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)
