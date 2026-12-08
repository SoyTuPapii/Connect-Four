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
	void setPiece(Piece);
	Piece getPiece() const;
	string getPieceAsString();
private:
	Piece myPiece;
};