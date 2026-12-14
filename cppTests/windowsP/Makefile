FLAGS = --std=c++17 -Wall -Werror
PROG = ProcessDemo
all: $(PROG)

%: %.cpp
	g++ $(CPPFLAGS) $< -o $@ $(CPPFLAGS)

clean:
	rm main.o functions.o main.exe