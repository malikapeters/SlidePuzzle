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

// Function to create a simple summary image with all game states
void createSimpleSummaryImage(const string& outputName, const vector<string>& imageFiles) {
    if (imageFiles.empty()) return;
    
    // Read the first image to get dimensions
    PGMimage firstImage;
    firstImage.read(imageFiles[0]);
    int subImageWidth, subImageHeight;
    firstImage.getDims(subImageWidth, subImageHeight);
    
    // Calculate optimal grid layout
    int numImages = imageFiles.size();
    int gridCols = ceil(sqrt(numImages));
    int gridRows = ceil(static_cast<double>(numImages) / gridCols);
    
    // Calculate summary image dimensions
    int summaryWidth = gridCols * subImageWidth;
    int summaryHeight = gridRows * subImageHeight;
    
    // Create empty white image for summary
    unsigned char* summaryData = new unsigned char[summaryWidth * summaryHeight];
    fill(summaryData, summaryData + summaryWidth * summaryHeight, 255); // Fill with white
    
    // Place each sub-image into the summary image
    for (size_t i = 0; i < imageFiles.size(); i++) {
        // Calculate position in grid
        int gridRow = i / gridCols;
        int gridCol = i % gridCols;
        
        // Calculate top-left position of this sub-image in the summary image
        int startX = gridCol * subImageWidth;
        int startY = gridRow * subImageHeight;
        
        // Read sub-image
        PGMimage subImage;
        subImage.read(imageFiles[i]);
        const unsigned char* subImageData = subImage.getBuffer();
        
        // Copy sub-image data to summary image
        for (int y = 0; y < subImageHeight; y++) {
            for (int x = 0; x < subImageWidth; x++) {
                int srcIdx = y * subImageWidth + x;
                int destIdx = (startY + y) * summaryWidth + (startX + x);
                summaryData[destIdx] = subImageData[srcIdx];
            }
        }
    }
    
    // Create and save the summary image
    PGMimage summaryImage;
    summaryImage.setImageData(summaryData, summaryWidth, summaryHeight);
    summaryImage.write(outputName);
    
    delete[] summaryData;
}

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
    string summaryOutput = "";
    int tileMargin = 0;      // Default margin between tiles in board images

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
        } else if (arg == "-x") {
            summaryOutput = argv[++i];
        } else if (arg == "-m") {
            tileMargin = atoi(argv[++i]);
        } else {
            inputImage = argv[i];
        }
    }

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

    // Store filenames for summary image
    vector<string> outputFiles;

    // Shuffle tiles and save after each move
    for (int moveNum = 1; moveNum <= numMoves+1; ++moveNum) {
        // Allocate output buffer to reconstruct image
        unsigned char* outputData = new unsigned char[imageWidth * imageHeight]();
        
        // Fill with white first if using tile margins
        if (tileMargin > 0) {
            fill(outputData, outputData + imageWidth * imageHeight, 255);
        }

        // Extract image data from tiles and reconstruct output image
        for (int r = 0; r < gridSize; r++) {
            for (int c = 0; c < gridSize; c++) {
                Tile* tile = tileManager.getTile(r, c);
                if (tile == nullptr) continue; // Skip empty tile

                const unsigned char* tileData = tile->getData();
                int tileWidth = imageWidth / gridSize;
                int tileHeight = imageHeight / gridSize;

                for (int y = 0; y < tileHeight - tileMargin; y++) {
                    for (int x = 0; x < tileWidth - tileMargin; x++) {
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
        for (int y = 0; y < tileHeight - tileMargin; y++) {
            for (int x = 0; x < tileWidth - tileMargin; x++) {
                int blackIdx = (emptyRow * tileHeight + y) * imageWidth + (emptyCol * tileWidth + x);
                outputData[blackIdx] = 0;
            }
        }

        // Save the current board image
        string outputFileName = outputBaseName + to_string(moveNum) + ".pgm";
        image.setImageData(outputData, imageWidth, imageHeight);
        image.write(outputFileName);
        
        // Store filename for summary image
        outputFiles.push_back(outputFileName);
        
        moveTiles(tileManager, gridSize); // Perform a move

        cout << "Saved: " << outputFileName << endl;

        delete[] outputData; // Free memory after each move
    }

    // Create summary image if requested
    if (!summaryOutput.empty()) {
        cout << "Generating summary image: " << summaryOutput << endl;
        createSimpleSummaryImage(summaryOutput, outputFiles);
        cout << "Summary image created successfully!" << endl;
    }

    return 0;
}