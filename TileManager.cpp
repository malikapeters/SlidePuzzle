#include <iostream>
#include <vector>
#include <cmath>
#include <random>

#include "TileManager.h"
#include "PGMimage.h"

    Tile::Tile(unsigned char *imageData, int width, int height, int row, int col, bool isBlack) {

    }

    Tile::~Tile() {
        delete [] imageData;
    }

    void Tile::setPosition(int r, int c) {
    }

    TileManager::TileManager(const PGMimage &image, int gridSize) {
    }

    TileManager::~TileManager() {
    }

    void TileManager::swapTiles(Tile src, Tile dest) {
    }

    bool TileManager::isValid(Tile src, Tile dest) {
        return false;
    }

    void TileManager::writeMove(const string &outputFile) {
    }

    int main (int argc, char* argv) {
        
        if (argc != 8) {
            cerr << "Found " << argc-1 << " arguments; expected 7\n";
            return 1;
        }
        // ./slidepuzzle -s 3 -o output -n 10 input.pgm

        int gridSize = atoi(argv[2]);
        int noMoves = atoi(argv[6]);

        string outputImage = argv[4];
        string inputImage = argv[7];

        PGMimage image;

        image.read(inputImage);
        int imageW, imageH, tileW, tileH;

        image.getDims(imageW, imageH);

        tileW = imageW / gridSize;
        tileH = imageH / gridSize;

        tileW = max(1, tileW);
        tileH = max(1, tileH);

        vector<int> tileIndices(gridSize*gridSize);
        for (int i=0; i<gridSize*gridSize; i++){
            tileIndices[i]=i;
        }

        random_shuffle(tileIndices.begin(), tileIndices.end());

        unsigned char* outputData = new unsigned char[imageW * imageH]();
        const unsigned char* inputData = image.getBuffer();

        for (int i=0; i<gridSize*gridSize; i++) {
            int sr = tileIndices[i] / gridSize;
            int sc = tileIndices[i] % gridSize;
            int dr = i / gridSize;
            int dc = i % gridSize;

            for (int y=0; y<tileH; y++) {
                for (int x=0; x<tileW; x++) {
                    if ((sr * tileH + y < imageH) && (sc * tileW + x < imageW) 
    			    && (dr * tileH + y < imageH) && (dc * tileW + x < imageW)) {
                        int srcIdx  = (sr * tileH + y) * imageW + (sc * tileW + x);
                        int destIdx = (dr * tileH + y) * imageW + (dc * tileW + x);
                        outputData[destIdx] = inputData[srcIdx];
    			    }
                }
            }
        }

        int lr = (gridSize * gridSize -1) / gridSize;
        int lc = (gridSize * gridSize -1) % gridSize;
        
        for (int y=0; y<tileHt; y++){
                for (int x=0; x<tileWd; x++){
                    if ((lr * tileHt + y < imageHeight) && (lc * tileWd + x < imageWidth)){
                        int blackIdx = (lr * tileHt + y) * imageWidth + (lc * tileWd + x);
                        outputData[blackIdx] = 0;
                    }
                }
        }

        image.setImageData(outputData, imageW, imageH);
        image.write("input.pgm");

        return 0;
        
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