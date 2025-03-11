// copyright, Patrick Marais
// Department of Computer Science
// University of Cape Town
// (c) 2025
// PART A
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <fstream>

#include "PGMimage.cpp"
#include "TileManager.h"

using namespace std;

int main(int argc, char* argv[])
{
    // check command line args: note a basic check - should be more robust, assumes all args are correct

    if (argc != 4)
    {
        cerr << "Found " << argc - 1 << " arguments; expected 3\n";
        return 1;
    }

    // grid size
    int gridSize = atoi(argv[1]);

    // input image and output image names
    string inImage = argv[2];
    string outImage  = argv[3];

    cout << "Parameters:\n";
    cout << " - board size: " << gridSize << endl;
    cout << " - input image: " << inImage << endl;
    cout << " - output image: " << outImage << endl;

    // read in initial image.

    PGMimage image;
    
    // note - the destructor will remove  the internal storage on heap when this variable leaves scope at end of main. DO NOT DELETE THE POINTER TO IMAGE STORAGE 
    // if needed, make a copy

    image.read(inImage);

    // work out tiles size
    int imageWidth, imageHeight, tileWd, tileHt;

    image.getDims(imageWidth, imageHeight);

    tileWd = imageWidth / gridSize;
    tileHt = imageHeight / gridSize;

    // check if  you need correct image size before actual split.

    tileWd = max(1, tileWd);
    tileHt = max(1, tileHt);
    
    vector<int> tileIndices(gridSize*gridSize);
    for (int i=0; i<gridSize*gridSize; i++){
    	tileIndices[i] = i;
    }
    
    random_shuffle(tileIndices.begin(), tileIndices.end());
    
    unsigned char* outputData = new unsigned char[imageWidth * imageHeight]();
    const unsigned char* inputData = image.getBuffer();
    
    for (int i=0; i<gridSize*gridSize; i++){
    	int sr = tileIndices[i] / gridSize;
    	int sc = tileIndices[i] % gridSize;
    	int dr = i / gridSize;
    	int dc = i % gridSize;
    	
    	for (int y=0; y<tileHt; y++){
    		for (int x=0; x<tileWd; x++){
    			if ((sr * tileHt + y < imageHeight) && (sc * tileWd + x < imageWidth) 
    			 && (dr * tileHt + y < imageHeight) && (dc * tileWd + x < imageWidth)){
    			 	int srcIdx  = (sr * tileHt + y) * imageWidth + (sc * tileWd + x);
    			 	int destIdx = (dr * tileHt + y) * imageWidth + (dc * tileWd + x);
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
	
    image.setImageData(outputData, imageWidth, imageHeight);
    image.write(outImage);

    return 0;
}
