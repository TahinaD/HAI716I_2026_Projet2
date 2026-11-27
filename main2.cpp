#include <algorithm>
#include <cstring>
#include "AgentPlayer.hpp"
using namespace std;

vector<string> couleurToString{"rouge", "bleu"};

bool isIntInput(char* input) {
	int sizeArgv = strlen(input);
	for (int i = 0; i < sizeArgv; i++) {
		if (!(isdigit(input[i])))
			return false;
	}
	return true;
}

bool allWearSameColor(vector<AgentPlayer> players, int nplayers, Couleur toMatch) {
	for (int i = 1; i < nplayers; i++) {
		if (players[i].getTshirtColor() != toMatch)
			return false;
	}
	return true;
}

void playTurn(vector<AgentPlayer> &players, int nplayers, bool & sameColor) {
	random_shuffle(players.begin(), players.end());
	AgentPlayer p1, p2;
	Couleur p1Color, p2Color;
	for (int k = 0; k < nplayers - 1; k += 2) {
		p1 = players[k];
		p2 = players[k+1];
		p1Color = p1.getTshirtColor();
		p2Color = p2.getTshirtColor();
		cout << "\nT-shirts " << couleurToString[p1Color] << " et ";
		cout << couleurToString[p2Color] << " : ";
		cout << (p1Color == p2Color ? "gagne" : "perdu") << "." << endl;
		p1.win(p2Color);
		p2.win(p1Color);
	}
	sameColor = allWearSameColor(players, nplayers, players[0].getTshirtColor());
}

int main(int argc, char** argv) {
	if (argc != 3 || !isIntInput(argv[1]) || !isIntInput(argv[2]) || atoi(argv[2]) < 2) {
		cout << "Argument 1 : taille de la population (au moins 2 joueurs)" << endl;
		cout << "Argument 2 : graine (positive)" << endl;
		return 0;
	}
	
	srand(atoi(argv[2]));

	int nplayers = atoi(argv[1]);
	vector<AgentPlayer> players;
	for (int k = 0; k < nplayers; k++)
		players.push_back(AgentPlayer());

	bool sameColor = false;
	int maxTurns = 2;
	for (int currentTurn = 1; currentTurn < maxTurns && !sameColor; currentTurn++)
		playTurn(players, nplayers, sameColor);

	if (sameColor)
		cout << "\nFin du jeu. Couleur adoptee : " << couleurToString[players[0].getTshirtColor()] << ".\n" << endl;
	else
		cout << "\nTour max atteint, pas d'unification de couleur.\n" << endl;
	
	return 0;
}
