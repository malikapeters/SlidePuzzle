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
#include "PGMimage.cpp"

using namespace std;

// Function to move the empty tile (black tile) randomly
void moveTiles(TileManager &tileManager, int gridSize) {
    int emptyRow, emptyCol;
    
    // Get the current position of the empty tile
    tileManager.getEmptyTilePosition(emptyRow, emptyCol);

    // Possible moves (Up, Down, Left, Right)
    vector<pair<int, int>> moves;
    if (emptyRow > 0) moves.push_back({emptyRow - 1, emptyCol}); // Move tile from above down
    if (emptyRow < gridSize - 1) moves.push_back({emptyRow + 1, emptyCol}); // Move tile from below up
    if (emptyCol > 0) moves.push_back({emptyRow, emptyCol - 1}); // Move tile from left to right
    if (emptyCol < gridSize - 1) moves.push_back({emptyRow, emptyCol + 1}); // Move tile from right to left

    // Randomly choose a valid move
    if (!moves.empty()) {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distr(0, moves.size() - 1);
        int index = distr(gen);
        
        int newRow = moves[index].first;
        int newCol = moves[index].second;

        // Swap the empty tile with the selected tile
        tileManager.moveTile(newRow, newCol);
    }
}

int main(int argc, char* argv[]) {
    // Check for command line arguments
    int gridSize = 0;
    string outputBaseName;
    int numMoves = 0;
    string inputImage;

    // Parse command-line arguments
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "-s") {
            gridSize = atoi(argv[++i]);
            if (gridSize % 2 == 0) {
                cerr << "Grid size must be an odd number.\n";
                return 1;
            }
        } else if (arg == "-o") {
            outputBaseName = argv[++i];
        } else if (arg == "-n") {
            numMoves = atoi(argv[++i]);
        } else {
            inputImage = argv[i];
        }
    }

    // Output parameters for debugging
    cout << "Parameters:\n";
    cout << " - Board size: " << gridSize << endl;
    cout << " - Output base name: " << outputBaseName << endl;
    cout << " - Number of moves: " << numMoves << endl;
    cout << " - Input image: " << inputImage << endl;

    // Read input image
    PGMimage image;
    image.read(inputImage);

    // Get image dimensions
    int imageWidth, imageHeight;
    image.getDims(imageWidth, imageHeight);

    // Get image buffer
    const unsigned char* inputData = image.getBuffer();

    // Create TileManager to handle tiles
    TileManager tileManager(inputData, imageWidth, imageHeight, gridSize);

    // Shuffle tiles and save after each move
    for (int moveNum = 1; moveNum <= numMoves+1; ++moveNum) {
        // Allocate output buffer to reconstruct image
        unsigned char* outputData = new unsigned char[imageWidth * imageHeight]();

        // Extract image data from tiles and reconstruct output image
        for (int r = 0; r < gridSize; r++) {
            for (int c = 0; c < gridSize; c++) {
                Tile* tile = tileManager.getTile(r, c);
                if (tile == nullptr) continue; // Skip empty tile

                const unsigned char* tileData = tile->getData();
                int tileWidth = imageWidth / gridSize;
                int tileHeight = imageHeight / gridSize;

                for (int y = 0; y < tileHeight; y++) {
                    for (int x = 0; x < tileWidth; x++) {
                        int destIdx = (r * tileHeight + y) * imageWidth + (c * tileWidth + x);
                        int srcIdx = y * tileWidth + x;
                        outputData[destIdx] = tileData[srcIdx];
                    }
                }
            }
        }

        // Get the actual empty tile position
        int emptyRow, emptyCol;
        tileManager.getEmptyTilePosition(emptyRow, emptyCol);

        // Set the empty tile (black)
        int tileWidth = imageWidth / gridSize;
        int tileHeight = imageHeight / gridSize;
        for (int y = 0; y < tileHeight; y++) {
            for (int x = 0; x < tileWidth; x++) {
                int blackIdx = (emptyRow * tileHeight + y) * imageWidth + (emptyCol * tileWidth + x);
                outputData[blackIdx] = 0;
            }
        }

        // Save the current board image
        string outputFileName = outputBaseName + to_string(moveNum) + ".pgm";
        image.setImageData(outputData, imageWidth, imageHeight);
        image.write(outputFileName);
        
        moveTiles(tileManager, gridSize); // Perform a move

        cout << "Saved: " << outputFileName << endl;

        delete[] outputData; // Free memory after each move
    }

    return 0;
}

