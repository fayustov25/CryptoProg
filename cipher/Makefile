CXX = g++
CXXFLAGS = -std=c++17 -O2 -I/ucrt64/include
LDFLAGS = -L/ucrt64/lib -lcryptopp

all: cipher.exe

cipher.exe: cipher.cpp
	$(CXX) $(CXXFLAGS) cipher.cpp -o cipher.exe $(LDFLAGS)

clean:
	del /Q cipher.exe
