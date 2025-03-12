#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <fstream>
#include <ctime>
#include <random>

#include "TileManager.h"
#include "PGMimage.h"

using namespace std;

void moveTiles(TileManager &tileManager, int gridSize) {

}

void shuffleTiles(int numMoves, int imageWidth, int imageHeight, int gridSize, TileManager tileManager, PGMimage image) {
    
}

int main (int argc, char* argv) {

    int gridSize = atoi(argv[2]);
    string outputImage = argv[4];
    int noMoves = atoi(argv[6]);
    string inputImage = argv[7];

}

/*
    PLAN OF ACTION
    1. read image in                        ** get code from Main.cpp **
    2. split image according to grid size   ** get code from Main.cpp **
    3. create tile indices                  ** get code from Main.cpp **
    4. store tiles + tile data in a vector

       - vector<Tiles> tileVector
       - should store each individual tile

    5. use flat indexing to store neighbours but in like a map?
    6. let last tile be black

    7. get neighbours of black tile         ** loop for inputed amount **
    8. swap with random neighbour           ** loop for inputed amount **
    9. write out image                      ** loop for inputed amount **
*/