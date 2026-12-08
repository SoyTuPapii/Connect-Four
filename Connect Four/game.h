#pragma once
#include "square.h"

class Game {
public:
	Game();
	~Game();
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
	//checks if move is valid
	bool isValidMove();
	//checks if player has won
	bool checkWin();
	//get col to drop in
	int getDropLocation();
	//drops piece in column
	void dropPiece(int);
	//checks if move is legal
	bool isValidMove(int);
	//checks for win
	bool CheckWin();
	//checks each direction for 4 in a row
	bool checkThisWay(int, int, int, int);
	//check if board is full
	bool boardIsFull();
	//gets good input for drop locaion
	int getGoodInput();


	Square** board;
	bool isPlayer2Turn;
};