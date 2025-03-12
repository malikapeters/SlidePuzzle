#ifndef TILE_MANAGER_H
#define TILE_MANAGER_H

#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <vector>

#include "PGMimage.h"

using namespace std;

/*
    load in image
    store as dynamically allocated array
    carve up into appropriate image tiles
    use sub arrays to generate new play states after # of single tile moves
    random moves, but valid
    can only move tile to adjacent tiles
    swap places, ie. data at that pos = data at move pos & vice versa
    generate new image after each move
*/

/*
    starting point will have to be black tile
    check if current position has valid adjacent tiles
    choose randomly between the valid adjacent tiles
    swap image data
    generate new image
*/

/*
    each tile has:
        1. data at the tile
        2. width, height
        3. row col
        4. neighbours
        5. isBlack bool
*/
class Tile {
    private:
        unsigned char* imageData;
        int width, height;
        int row, col;

    public:
        Tile(int w, int h, int r, int c, const unsigned char* data)
            : width(w), height(h), row(r), col(c) {
            imageData = new unsigned char*[w * h];
            copy(data, data + (w * h), imageData);

        ~Tile() {
            delete[] imageData;
        }

        const unsigned char* getData() const { return imageData; }
        int getRow() const { return row; }
        int getCol() const { return col; }

        void move(int newR, int newC) {
            row = newR;
            col = newCol;
        }
};

class TileManager {
    private:
        vector<int> tileIndices;
        int gridSize;
        int tileWidth, tileHeight;
        int imageWidth, imageHeight;

    public:
        TileManager(const PGMimage& image, int gridSize);
        ~TileManager();

        void writeTilesToPGM(const std::string &outputPrefix);
        bool isValid(int srcIndex, int destIndex);  // Change to match implementation
        void swapTiles(int srcIndex, int destIndex); // Change to match implementation
        void writeMove(const string& outputFile);
};

#endif