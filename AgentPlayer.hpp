#ifndef AGENTPLAYER_H
#define AGENTPLAYER_H
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;

enum Couleur{ROUGE, BLEU};
enum Regle{SIMPLEMAJORITY, MOSTREWARDING, MAJORITYLASTTHIRD, FIVECHANGE, TETU};

class AgentPlayer
{
	public:
		AgentPlayer(int givenPlayerID, int ruleToFollow);
		Couleur getTshirtColor();
		void win(Couleur gagnante);
		void changeTshirt();
		string getName();
		string getScores();

		void setMajority(Couleur maj);
		void followSimpleMajority();
		void followMostRewarding();
		void followMajorityLastThird();
		void followFiveChange();
		void followRule();
		void resetMemory();

	private:
		const int playerID;
		const Regle rule;
		Couleur tshirt;
		Couleur majority;
		int winRed = 0;
		int winBlue = 0;
		vector<int> seenColors = vector<int>(2,0);
		vector<Couleur> history;
};

#endif