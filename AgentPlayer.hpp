#ifndef AGENTPLAYER_H
#define AGENTPLAYER_H
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <stack>
using namespace std;

enum Couleur{ROUGE, BLEU};

class AgentPlayer
{
	public:

		AgentPlayer();
		Couleur getTshirtColor();
		void win(Couleur gagnante);
		void changeTshirt();

	private:
		Couleur tshirt;
		int winRed = 0;
		int winBlue = 0;
		vector<int> seenColors = vector<int>(2,0);
		stack<Couleur> history;
};

#endif