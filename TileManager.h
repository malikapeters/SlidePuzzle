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
        }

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
        vector<vector<Tile*>> grid;
        int gridSize;
        int emptyRow, emptyCol;

    public:
        TileManager(const unsigned char* imageData, int imageWidth, int imageHeight, int size)
            : gridSize(size), emptyRow(size - 1), emptyCol(size - 1) {  // Empty tile starts at bottom-right

            int tileWidth = imageWidth / gridSize;
            int tileHeight = imageHeight / gridSize;

            grid.resize(gridSize, std::vector<Tile*>(gridSize, nullptr));

            for (int r = 0; r < gridSize; r++) {
                for (int c = 0; c < gridSize; c++) {
                    if (r == emptyRow && c == emptyCol) continue; // Skip empty tile

                    int srcX = c * tileWidth;
                    int srcY = r * tileHeight;
                    unsigned char* tileData = new unsigned char[tileWidth * tileHeight];

                    for (int y = 0; y < tileHeight; y++) {
                        for (int x = 0; x < tileWidth; x++) {
                            int srcIdx = (srcY + y) * imageWidth + (srcX + x);
                            int dstIdx = y * tileWidth + x;
                            tileData[dstIdx] = imageData[srcIdx];
                        }
                    }

                    grid[r][c] = new Tile(tileWidth, tileHeight, r, c, tileData);
                    delete[] tileData; // Safe to delete after Tile constructor copies data
                }
            }
        }

        ~TileManager() {
            for (auto& row : grid) {
                for (auto& tile : row) {
                    delete tile;
                }
            }
        }

        Tile* getTile(int r, int c) const {
            if (r >= 0 && r < gridSize && c >= 0 && c < gridSize) {
                return grid[r][c];
            }
            return nullptr; // Return nullptr for out-of-bounds access    
        }

        bool moveTile(int r, int c) {
            if ((abs(r - emptyRow) == 1 && c == emptyCol) ||
                (abs(c - emptyCol) == 1 && r == emptyRow)) {

                swap(grid[emptyRow][emptyCol], grid[r][c]);
                emptyRow = r;
                emptyCol = c;
                return true;
            }
            return false;
        }

        void getEmptyTilePosition(int &r, int &c) const {
            r = emptyRow;
            c = emptyCol;
        }

};

#endif