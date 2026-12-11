#pragma once
#include <string>
using namespace std;

enum Piece {
	blank,
	red,
	black
};

class Square {
public:
	Square();
	~Square();
	//sets piece of square
	void setPiece(Piece);
	//returns piece at square
	Piece getPiece() const;
	//returns squares piece as an "R" or "B"
	string getPieceAsString();
private:
	Piece myPiece;
};