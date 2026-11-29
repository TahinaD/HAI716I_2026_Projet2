#include <algorithm>
#include <cstring>
#include <random>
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

void playTurn(vector<AgentPlayer> &players, vector<int> &indexes, int nplayers, unsigned seed, bool & sameColor, bool reset) {
	if (reset) {
		for (int i = 0; i < nplayers; i++)
			players[i].resetMemory();
		cout << "Memoire des joueurs reinitialisee." << endl;
	}
	shuffle(indexes.begin(), indexes.end(), default_random_engine(seed));
	for (int k = 0; k < nplayers - 1; k += 2)
		meeting(players[indexes[k]], players[indexes[k+1]]);
	for (int i = 0; i < nplayers; i++)
		players[i].followRule();

	Couleur majority = findMajority(players, nplayers);
	for (int i = 0; i < nplayers; i++)
		players[i].setMajority(majority);
	sameColor = allWearSameColor(players, nplayers, players[0].getTshirtColor());
}

int main(int argc, char** argv) {
	if (argc != 3 || (strcmp(argv[1], "base_game") && strcmp(argv[1], "new_rules") && strcmp(argv[1], "tetus") && strcmp(argv[1], "memoire")) || !isIntInput(argv[2])) {
		cout << "Argument 1 : " << endl;
		cout << "- base_game : jeu du t-shirt, 16 joueurs, 30 tours maximum" << endl;
		cout << "	joueurs pairs -> regle majorite simple" << endl;
		cout << "	joueurs impairs -> regle plus grande recompense cummulee" << endl;
		cout << "- new_rules : jeu du t-shirt, 16 joueurs, 30 tours maximum" << endl;
		cout << "	joueurs 0 mod 4 -> regle majorite simple" << endl;
		cout << "	joueurs 1 mod 4 -> regle plus grande recompense cummulee" << endl;
		cout << "	joueurs 2 mod 4 -> regle majorite trois dernieres" << endl;
		cout << "	joueurs 3 mod 4 -> regle changement sur cinq" << endl;
		cout << "- tetus : mode new_rules, mais les deux derniers joueurs ne changent jamais de t-shirt." << endl;
		cout << "- memoire : mode new_rules, mais la memoire des joueurs est reinitialisee tous les 7 tours." << endl;
		cout << "Argument 2 : graine (positive)" << endl;
		return 0;
	}
	
	unsigned seed = atoi(argv[2]);
	srand(seed);

	int nplayers = 16;
	vector<AgentPlayer> players;
	vector<int> indexes;
	cout << "\nJEU DU T-SHIRT\n" << endl;
	if (!strcmp(argv[1], "base_game")) {
		for (int k = 0; k < nplayers; k++) {
			players.push_back(AgentPlayer(k, k%2));
			indexes.push_back(k);
		}
	} else {
		int k = 0;
		for (; k < nplayers - 2; k++) {
			players.push_back(AgentPlayer(k, k%4));
			indexes.push_back(k);
		}
		int irule = (!strcmp(argv[1], "tetus") ? 4 : k%4);
		players.push_back(AgentPlayer(k, irule));
		indexes.push_back(k);
		k++;
		irule = (!strcmp(argv[1], "tetus") ? 4 : k%4);
		players.push_back(AgentPlayer(k, irule));
		indexes.push_back(k);
	}

	cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

	bool sameColor = false, memoryReset = !strcmp(argv[1], "memoire");
	int maxTurns = 30;
	for (int currentTurn = 1; currentTurn < maxTurns && !sameColor; currentTurn++) {
		cout << "\n********************* Tour " << currentTurn << " *********************\n" << endl;
		playTurn(players, indexes, nplayers, seed, sameColor, (currentTurn%7 == 1 && memoryReset));	
	}

	cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << endl;

	if (sameColor)
		cout << "Fin du jeu. Couleur adoptee : " << couleurToString[players[0].getTshirtColor()] << ".\n" << endl;
	else
		cout << "Tour max atteint, pas d'unification de couleur.\n" << endl;
	return 0;
}
