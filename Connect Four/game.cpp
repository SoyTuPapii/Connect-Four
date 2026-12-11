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
	int playerCount = -1;
	bool twoPlayers = false;
	do {
		cout << "How many players? (1-2)";
		if (!(cin >> playerCount)) {
			cin.clear(); //resets error
			cin.ignore(1000, '\n'); //discards unwanted input
			playerCount = -1;
		}
		if ((playerCount != 1 && playerCount != 2))
			cout << "Invalid input. Please try again.\n";
		if (playerCount == 2)
			twoPlayers = true;
	} while ((playerCount != 1 && playerCount != 2));
	do {
		isPlayer2Turn = !isPlayer2Turn;
		printBoard();
		if (!twoPlayers && isPlayer2Turn)
			computerMove();
		else if (!move())
			break;
		printBoard();//updates board
		system("pause");

	} while (!checkWin() && !boardIsFull());
	if(checkWin())
		cout << (isPlayer2Turn ? "black" : "red") << " has won the game!\n";
	else 
		cout << "Board is full. Game ends in a tie.\n";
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
	if (boardIsFull())
		return false;
	dropPiece(getDropLocation());
	return true;
}

int Game::getDropLocation() {
	int dropLocation = -1;
	bool isGood = true;
	do {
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
		}
		if ((col < 1 || col > 7))
			cout << "Invalid input. Please try again.\n";
	} while (col < 1 || col > 7);
	return col - 1;
}

bool Game::checkWin() {
	for (int row = 0; row < 6; row++) {
		for (int col = 0; col < 7; col++) {
			if (board[row][col].getPiece() == blank)
				continue;
			if (checkThisWay(row, col, 0, 1, 1) || //right
				checkThisWay(row, col, 1, 0, 1) || //down
				checkThisWay(row, col, 1, 1, 1) || //downright
				checkThisWay(row, col, 1, -1, 1)) //downleft
				return true;
		}
	}
	return false;
}

bool Game::checkThisWay(int row, int col, int rowDirection, int colDirection, int count) {
	if (count == 4)return true;
	int nextRow = row + (count * rowDirection); //moves "count" pieces over
	int nextCol = col + (count * colDirection);
	if (nextRow < 0 || nextRow >= 6 || nextCol < 0 || nextCol >= 7)return false;//check if inside board
	if (board[row][col].getPiece() != board[nextRow][nextCol].getPiece())return false;//check if next piece is the same color

	return(checkThisWay(row, col, rowDirection, colDirection, count + 1));
}
void Game::computerMove() {
	int colToDrop = findBestMove();//find move
	dropPiece(colToDrop);
}

int Game::findDropSpot() {
	int cols[7] = {3, 4, 2, 5, 1, 6, 0}; //plays in middle if possible
	for (int i=0; i < size(cols);i++) {
		if (isValidMove(cols[i]))
			return cols[i];
	}
	return -1;
}

int Game::findBestMove() {
	int best = -1;
	for (int target = 4; target > 1; target--) { //checks from 4 consecutive to 2
		best = findConsecutiveMove(black, target);
		if (best != -1) return best;
		//block red from winning
		if (target == 4) {
			best = findConsecutiveMove(red, target);
			if (best != -1)//if red can win, block
				return best;
		}
	}
	return findDropSpot();//no best spot
}

int Game::findConsecutiveMove(Piece color, int target) {
	for (int col = 0; col < 7; col++) {
		if (!isValidMove(col))
			continue;//skips
		int row = 5;//start at bottom
		while (board[row][col].getPiece() != blank)
			row -= 1; //go up one
		board[row][col].setPiece(color);
		bool goodSpot = (checkConsecutive(row, col, 0, 1, target) || //right
			checkConsecutive(row, col, 1, 0, target) || //down
			checkConsecutive(row, col, 1, 1, target) || //downright
			checkConsecutive(row, col, 1, -1, target));//downleft
		board[row][col].setPiece(blank);//remove the temp piece

		if (goodSpot)
			return col; //return column if a good spot is found
	}
	return -1; //if no good spot is found

}

bool Game::checkConsecutive(int row, int col, int rowDirection, int colDirection, int target) {
	int count = 1; //start with piece being checked
	//count in both (forward and backward) directions
	for (int direction = -1; direction <= 1; direction += 2) {
		//check consecutive pieces in current direction
		for (int i = 1; i < target;i++) {
			int nextRow = row + (i * rowDirection * direction); //moves i spots over
			int nextCol = col + (i * colDirection * direction);
			//check if inside board. If not, ends loop
			if (nextRow < 0 || nextRow >= 6 || nextCol < 0 || nextCol >= 7)break;
			//check if next piece is the same color. If not, ends loop
			if (board[row][col].getPiece() != board[nextRow][nextCol].getPiece())break;
			count++; //if matching color piece is found
		}
	}
	return count >= target;
}