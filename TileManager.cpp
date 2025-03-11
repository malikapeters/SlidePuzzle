#include "TileManager.h"

    Tile::Tile(unsigned char *imageData, int width, int height, int row, int col, bool isBlack) {

    }

    Tile::~Tile() {
        delete [] imageData;
    }

    void Tile::setPosition(int r, int c) {
    }

/*
    PLAN OF ACTION
    1. get image
    2. random image to mix it up
    3. create tile arrays/vectors which can be used to swap tiles easier
*/

    TileManager::TileManager(const PGMimage &image, int gridSize) {
    }

    TileManager::~TileManager() {
    }

    void TileManager::swapTiles(Tile src, Tile dest) {
    }

    bool TileManager::isValid(Tile src, Tile dest)
    {
        return false;
    }

    void TileManager::writeMove(const string &outputFile)
    {
    }
