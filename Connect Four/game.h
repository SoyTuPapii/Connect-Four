#pragma once
#include "square.h"

class Game {
public:
	//constructor
	Game();
	//destructor
	~Game();
	//manages gameplay
	void play();
private:
	//prints the board
	void printBoard();
	//prints boarder of board
	void printBoarder();
	//prints lines between each space in row
	void printRow(int row);
	//prints column numbers at bottom of board
	void printBottomNumbers();
	//displays which players turn it is
	void printPlayerTurn() const;
	//gets players column choice, if they can
	bool move();
	//checks if player has won
	bool checkWin();
	//get col to drop in
	int getDropLocation();
	//drops piece in column
	void dropPiece(int);
	//checks if move is legal
	bool isValidMove(int);
	//checks direction for 4 in a row
	bool checkThisWay(int, int, int, int, int);
	//check if board is full
	bool boardIsFull();
	//gets good input for drop locaion
	int getGoodInput();

	//Computer Logic methods:
	//calls for computer move
	void computerMove();
	//find a spot for computer to drop a piece if no best moves avilable
	int findDropSpot();
	//finds move that will connect to other pieces or block opponent
	int findBestMove();
	//searches for a move that creates a target number of consecutive pieces
	int findConsecutiveMove(Piece, int);
	//determines if target of consecutive pieces are met
	bool checkConsecutive(int, int, int, int, int);
	Square** board;
	bool isPlayer2Turn;
};