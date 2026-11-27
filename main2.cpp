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

Couleur findMajority(vector<AgentPlayer> players, int nplayers) {
	int tshirtsRouges = 0;
	for (int i = 0; i < nplayers; i++)
		tshirtsRouges += (players[i].getTshirtColor() == Couleur::ROUGE ? 1 : 0);
	cout << "nombre de rouges : " << tshirtsRouges << ", nombres de bleus : " << (nplayers - tshirtsRouges) << "." << endl;
	return (tshirtsRouges > nplayers - tshirtsRouges ? Couleur::ROUGE : Couleur::BLEU);
}

void meeting(AgentPlayer &p1, AgentPlayer &p2) {
	Couleur p1Color = p1.getTshirtColor(), p2Color = p2.getTshirtColor();
	cout << "T-shirts joueur " << p1.getName() << p1.getScores();
	cout << " et joueur " << p2.getName() << p2.getScores() << " : ";
	cout << (p1Color == p2Color ? "gagnent" : "perdent") << "." << endl;
	p1.win(p2Color);
	p2.win(p1Color); 
}

void playTurn(vector<AgentPlayer> &players, vector<int> &indexes, int nplayers, bool & sameColor) {
	random_shuffle(indexes.begin(), indexes.end());
	for (int k = 0; k < nplayers - 1; k += 2)
		meeting(players[indexes[k]], players[indexes[k+1]]);
	for (int i = 0; i < nplayers; i++) {
		players[i].followRule();
	}
	Couleur majority = findMajority(players, nplayers);
	for (int i = 0; i < nplayers; i++)
		players[i].setMajority(majority);
	sameColor = allWearSameColor(players, nplayers, players[0].getTshirtColor());
}

int main(int argc, char** argv) {
	if (argc != 3 || !isIntInput(argv[2]) || !isIntInput(argv[1]) || atoi(argv[1]) < 2) {
		cout << "Argument 1 : taille de la population (au moins 2 joueurs)" << endl;
		cout << "Argument 2 : graine (positive)" << endl;
		return 0;
	}
	
	srand(atoi(argv[2]));

	int nplayers = atoi(argv[1]);
	vector<AgentPlayer> players;
	vector<int> indexes;
	cout << "\nJEU DU T-SHIRT\n" << endl;
	for (int k = 0; k < nplayers/2; k++) {
		players.push_back(AgentPlayer(k, Regle::SIMPLEMAJORITY));
		indexes.push_back(k);
	}
	for (int k = nplayers/2; k < nplayers; k++) {
		players.push_back(AgentPlayer(k, Regle::MOSTREWARDING));
		indexes.push_back(k);
	}
	cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

	bool sameColor = false;
	int maxTurns = 30;
	for (int currentTurn = 1; currentTurn < maxTurns && !sameColor; currentTurn++) {
		cout << "\n********************* Tour " << currentTurn << " *********************\n" << endl;
		playTurn(players, indexes, nplayers, sameColor);	
	}

	cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << endl;

	if (sameColor)
		cout << "Fin du jeu. Couleur adoptee : " << couleurToString[players[0].getTshirtColor()] << ".\n" << endl;
	else
		cout << "Tour max atteint, pas d'unification de couleur.\n" << endl;
	return 0;
}
