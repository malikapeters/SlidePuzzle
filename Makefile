TileManager.exe: TileManager.cpp
	g++ TileManager.cpp -o TileManager.exe -std=c++20
	./TileManager.exe -s 3 -o output -n 5 -x summary.pgm -m 4 mona512.pgm

clean:
	rm TileManager.exe
