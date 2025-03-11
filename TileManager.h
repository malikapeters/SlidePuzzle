#ifndef TILE_MANAGER_H
#define TILE_MANAGER_H

#include <iostream>
#include <vector>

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
        bool isBlack;

    public:
        Tile(unsigned char* imageData, int width, int height, int row, int col, bool isBlack = false);
        ~Tile();

        unsigned char* getData() const {
            return imageData;
        }
        int getWidth() const {
            return width;
        }
        int getHeight() const {
            return height;
        }
        int getRow() const {
            return row;
        }
        int getCol() const {
            return col;
        }
        bool getIsBlack() const {
            return isBlack;
        }
        vector<int> getNeighbours(int r, int c);

        void setPosition(int r, int c);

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

        void swapTiles(Tile src, Tile dest);
        bool isValid(Tile src, Tile dest);
        void writeMove(const string& outputFile);

};

#endif