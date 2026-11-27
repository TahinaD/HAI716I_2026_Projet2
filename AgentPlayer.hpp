#ifndef AGENTPLAYER_H
#define AGENTPLAYER_H
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <stack>
using namespace std;

enum Couleur{ROUGE, BLEU};
enum Regle{SIMPLEMAJORITY, MOSTREWARDING};

class AgentPlayer
{
	public:

		AgentPlayer(int givenPlayerID, Regle ruleToFollow);
		Couleur getTshirtColor();
		void win(Couleur gagnante);
		void changeTshirt();
		string getName();
		string getScores();

		void setMajority(Couleur maj);
		void followSimpleMajority();
		void followMostRewarding();
		void followRule();

	private:
		const int playerID;
		Couleur tshirt;
		Couleur majority;
		const Regle rule;
		int winRed = 0;
		int winBlue = 0;
		vector<int> seenColors = vector<int>(2,0);
		stack<Couleur> history;
};

#endif