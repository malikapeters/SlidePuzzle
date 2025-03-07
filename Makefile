main.exe: main.cpp
	g++ main.cpp -o main.exe -std=c++11
	./main.exe 5 mona512.pgm output.pgm

clean:
	rm *.o main.exe
