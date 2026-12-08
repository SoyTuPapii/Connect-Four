#include "game.h"
#include "square.h"
#include<iostream>
using namespace std;

Game::Game() {
	board = new Square * [6];
	for (int row = 0; row < 6; row++) {
		board[row] = new Square[7];
		for (int col = 0; col < 7; col++)
			board[row][col].setPiece(blank);
	}
	isPlayer2Turn = true;//flipped for play() loop
}

Game::~Game() {
	for (int row = 0; row < 6; row++)
		delete[] board[row];
	delete[]board;
}

void Game::play() {
	do {
		isPlayer2Turn = !isPlayer2Turn;
		printBoard();
		if (!move())
			break;
		system("pause");
		printBoard();//updates board
	} while (!boardIsFull()); //CHANGE TO CHECKWIN()!!!!!!!!!!!!---------------------------------------------------
}

void Game::printBoard() {
	system("cls");
	for (int row = 0; row < 6; row++) {
		printBoarder();
		printRow(row);
	}
	printBoarder();
	printBottomNumbers();
	printPlayerTurn();
}

void Game::printBoarder() {
	cout << " ";
	for (int i = 0; i < 7; i++)
		cout << "+---";
	cout << "+\n";
}

void Game::printRow(int row) {
	for (int i = 0; i < 7; i++)
		cout << "| " << board[row][i].getPieceAsString() << " ";
	cout << "|\n";
}

void Game::printBottomNumbers() {
	cout << " ";
	for (int i = 0; i < 7; i++)
		cout << "  " << i+1 << " ";
	cout << endl;
}

void Game::printPlayerTurn() const{
	cout << "It is " << (isPlayer2Turn ? "black" : "red") << "'s turn.\n";

}
bool Game::move() {
	if (!boardIsFull()) {
		int dropColumn = getDropLocation();
		if (isValidMove(dropColumn)) {
			dropPiece(dropColumn);
			return true;
		}
	}
	cout << "Board is full. Game ends in a tie.\n";
	return false;
}

int Game::getDropLocation() {
	int dropLocation = -1;
	bool isGood = true;
	do {
		printBoard();
		if (!isGood)
			cout << "Bad selection, try again.\n";
		dropLocation = getGoodInput();
		isGood = isValidMove(dropLocation);
	} while (!isGood);

	return dropLocation;
}

void Game::dropPiece(int col) {
	for (int i = 5; i >= 0; i--) {
		if (board[i][col].getPiece() == blank) {
			board[i][col].setPiece(isPlayer2Turn ? black : red);
			return;
		}
	}
}

bool Game::isValidMove(int dropColumn) {
	if (board[0][dropColumn].getPiece() == blank)
		return true;
	return false;
}
	
bool Game::boardIsFull() {
	for (int col = 0; col < 7; col++) {
		if (board[0][col].getPiece() == blank) //check top row
			return false;
	}

	return true; //if board is full
}

int Game::getGoodInput() {
	int col = -1;
	do {
		cout << "Pick a column to drop a piece (1-7): ";
		if (!(cin >> col)) {
			cin.clear(); //resets error
			cin.ignore(1000, '\n'); //disgards unwanted input
			col = -1;
			if((col < 1 || col > 7))
				cout << "Invalid input. Please try again.\n";
		}
	} while (col < 1 || col > 7);
	return col - 1;
}

//bool Game::CheckWin() {
//	for (int row = 0; row < 6; row++) {
//		for (int col = 0; col < 7; col++) {
//			if (board[row][col].getPiece() == blank)
//				continue;
//			if (checkThisWay(row, col, 0, 1) || //right
//				checkThisWay(row, col, 1, 0) || //left
//				checkThisWay(row, col, 1, 1) || //downright
//				checkThisWay(row, col, 1, -1)) //downleft
//				return true;
//		}
//	}
//}

//bool checkThisWay(int row, int col, int rowDirection, int colDirection) {
//	for (int i = 1; i < 4; i++) {
//		int nextRow = row + (i * rowDirection);
//		int nextCol = col + (i * colDirection);
//
//		if (nextRow < 0 || nextRow > 6 || nextCol < 0 || nextCol>7)//check if inside board
//			return false;
//	}
//}