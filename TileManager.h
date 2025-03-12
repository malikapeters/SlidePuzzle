#ifndef TILE_MANAGER_H
#define TILE_MANAGER_H

#include <vector>
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include "PGMimage.h"

class Tile {
private:
    unsigned char* imageData; // Store tile's image data
    int width, height;
    int row, col; // Position on the grid

public:
    Tile(int w, int h, int r, int c, const unsigned char* data)
        : width(w), height(h), row(r), col(c) {
        imageData = new unsigned char[w * h];
        std::copy(data, data + (w * h), imageData);
    }

    ~Tile() {
        delete[] imageData;
    }

    void move(int newRow, int newCol) {
        row = newRow;
        col = newCol;
    }

    int getRow() const { return row; }
    int getCol() const { return col; }
    const unsigned char* getData() const { return imageData; }
};

class TileManager {
private:
    std::vector<std::vector<Tile*>> grid;
    int gridSize;
    int emptyRow, emptyCol; // Track the empty tile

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
        if ((std::abs(r - emptyRow) == 1 && c == emptyCol) ||
            (std::abs(c - emptyCol) == 1 && r == emptyRow)) {

            std::swap(grid[emptyRow][emptyCol], grid[r][c]);
            emptyRow = r;
            emptyCol = c;
            return true;
        }
        return false;
    }

    // Function to get the current empty tile position
    void getEmptyTilePosition(int &r, int &c) const {
        r = emptyRow;
        c = emptyCol;
    }
};

#endif // TILE_MANAGER_H
