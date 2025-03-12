#include <iostream>
#include <vector>
#include <cmath>
#include <random>

#include "TileManager.h"
#include "PGMimage.h"

    //////////////////////TILE/////////////////////////

    Tile::Tile(unsigned char *imageData, int width, int height, int row, int col, bool isBlack) {
        this->imageData = imageData;
        this->width = width;
        this->height = height;
        this->row = row;
        this->col = col;
        this->isBlack = isBlack;

    }

    Tile::~Tile() {
        delete [] imageData;
    }

    void Tile::setPosition(int r, int c) {
        this->row = r;
        this->col = c;
    }

    /////////////////////TILE MANAGER////////////////////////

    TileManager::TileManager(const PGMimage &image, int gridSize) {
        this->gridSize = gridSize;
        
        int imageW, imageH, tileW, tileH;

        image.getDims(imageW, imageH);
        tileW = imageW/gridSize;
        tileH = imageH/gridSize;
        tileW = max(1, tileW);
        tileH = max(1, tileH);

        this->imageWidth = imageW;
        this->imageHeight = imageH;
        this->tileWidth = tileW;
        this->tileHeight = tileH;

        vector<int> tileIndices(gridSize*gridSize);
        for (int i=0; i<gridSize*gridSize; i++) {
            tileIndices[i] = i;
        }

        const unsigned char* data = image.getBuffer();

        for (int i=0; i<gridSize*gridSize; i++) {
            int r = i / gridSize;
            int c = i % gridSize;
            
            // Allocate memory for the tile image data
            unsigned char* tileData = new unsigned char[tileW * tileH];
            
            // Copy the relevant portion of the image to the tile
            for (int y = 0; y < tileH; y++) {
                for (int x = 0; x < tileW; x++) {
                    if ((r * tileH + y < imageH) && (c * tileW + x < imageW)) {
                        int srcIdx = (r * tileH + y) * imageW + (c * tileW + x);
                        int destIdx = y * tileW + x;
                        tileData[destIdx] = data[srcIdx];
                    }
                }
            }

            // Check if this is the black tile (bottom right corner)
            bool isBlack = (i == gridSize*gridSize - 1);
            
            // Create the tile and add it to our tiles vector
            Tile tile(tileData, tileW, tileH, r, c, isBlack);
            tiles.push_back(tile);
        }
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
        
        TileManager tileManager;

        tileManager(image, gridSize);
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