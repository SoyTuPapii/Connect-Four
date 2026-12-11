#include<iostream>
#include <cctype>
#include "game.h"

using namespace std;

int main(int argc, char* argv[]) {
	char playAgain;
	do {
		Game myGame;
		myGame.play();
		cout << "Do you want to play again? (Y/N): ";
		cin >> playAgain;
	} while(tolower(playAgain) == 'y');
	return 0;
}