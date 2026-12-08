#include "square.h"
#include <string>
#include<iostream>
using namespace std;

Square::Square() {
	myPiece = blank;
}
Square::~Square() {
	//nothing is dynamically allocated on the heap
}
void Square::setPiece(Piece newPiece) {
	myPiece = newPiece;
}
Piece Square::getPiece() const {
	return myPiece;
}
string Square::getPieceAsString() {
	switch (myPiece) {
	case blank:
		return " ";
	case red:
		return "R";
	case black:
		return "B";
	default:
		cerr << "myPiece out of range. This is really bad!";
		return " ";
	}
}