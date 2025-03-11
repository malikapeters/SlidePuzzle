#ifndef TILE_MANAGER_H
#define TILE_MANAGER_H

#include <iostream>

using namespace std;

/*
    You will need to load in an image — stored as a dynamically allocated array — 
    and then carve it up into appropriate image tiles and use these image sub-arrays 
    to generate new play states (represented as ‘tiled’ images) after a given number 
    of single tile moves. Each move should be randomly chosen, but must be valid — 
    we can only move a tile into the currently empty slot if it is adjacent to the 
    empty slot, and in moving it, the empty slot moves to the tile’s previous 
    location (a swap basically). After each move, you must generate a new tiled 
    image which shows the current state of the ‘board’. This will differ from the 
    previous image by only one “tile” move.
*/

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

        unsigned char* getData() const{
            return imageData;
        }
        int getWidth() const{
            return width;
        }
        int getHeight() const{
            return height;
        }
        int getRow() const{
            return row;
        }
        int getCol() const{
            return col;
        }
        bool getIsBlack() const{
            return isBlack;
        }
        

};