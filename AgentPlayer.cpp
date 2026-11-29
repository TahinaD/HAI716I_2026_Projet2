#include "AgentPlayer.hpp"

vector<Regle> reglesVector{SIMPLEMAJORITY, MOSTREWARDING, MAJORITYLASTTHIRD, FIVECHANGE, TETU};
vector<string> rulesToStrings{"simple majorite", "plus grosse recompense cummulee", 
    "majorite trois dernieres couleurs", "changement sur cinq", "tetu"};

AgentPlayer::AgentPlayer(int givenPlayerID, int ruleToFollow)
    : playerID {givenPlayerID}
    , rule {reglesVector[ruleToFollow]}
{
    tshirt = (rand() < RAND_MAX/2 ? Couleur::ROUGE : Couleur::BLEU);
    majority = tshirt;
    cout << "Joueur " << getName() << ", regle " << rulesToStrings[rule] << "." << endl;
}

Couleur AgentPlayer::getTshirtColor() {
    return tshirt;
}

string AgentPlayer::getName() {
    string stringCouleur = (tshirt == Couleur::ROUGE ? " rouge" : " bleu");
    return to_string(playerID) + stringCouleur;
}

string AgentPlayer::getScores() {
    string ret = " (r:";
    ret += to_string(winRed) + ", b:";
    ret += to_string(winBlue) + ")";
    return ret;
}

void AgentPlayer::win(Couleur couleur)
{
    if (tshirt == Couleur::ROUGE)
        winRed += (couleur == tshirt ? 1 : -1);
    if (tshirt == Couleur::BLEU)
        winBlue += (couleur == tshirt ? 1 : -1);
    seenColors[couleur] = couleur;
    history.push_back(couleur);
}

void AgentPlayer::setMajority(Couleur maj) {
    majority = maj;
}

void AgentPlayer::followSimpleMajority() {
    if (tshirt != majority)
        changeTshirt();
}

void AgentPlayer::followMostRewarding() {
    if ((winRed > winBlue && tshirt == Couleur::BLEU) || (winRed < winBlue && tshirt == Couleur::ROUGE))
        changeTshirt();
}

void AgentPlayer::followMajorityLastThird() {
    if (history.size() > 3) {
        int countRed = 0, sizeHist = history.size();
        for (int i = sizeHist - 4; i < sizeHist - 1; i++)
            countRed += (history[i] == Couleur::ROUGE ? 1 : 0);
        if ((countRed > 1 && tshirt == Couleur::BLEU) || (countRed < 2 && tshirt == Couleur::ROUGE))
            changeTshirt();
    }
}

void AgentPlayer::followFiveChange() {
    if (history.size() > 3) {
        int sizeHist = history.size();
        Couleur forCertitude = history[sizeHist - 6];
        bool fiveSameColors = true;
        for (int i = sizeHist - 5; i < sizeHist - 1 && fiveSameColors; i++)
            fiveSameColors = (history[i] == forCertitude);
        if (fiveSameColors && tshirt != forCertitude)
            changeTshirt();
    }
}

void AgentPlayer::followRule() {
    switch(rule) {
		case Regle::SIMPLEMAJORITY:
			followSimpleMajority();
		break;
		case Regle::MOSTREWARDING:
			followMostRewarding();
		break;
		case Regle::MAJORITYLASTTHIRD:
			followMajorityLastThird();
		break;
		case Regle::FIVECHANGE:
			followFiveChange();
		break;
        default:
        break;
	}
}

void AgentPlayer::changeTshirt() {
    cout << "Joueur " << getName() << ", " << "regle " << rulesToStrings[rule];
    cout << " : changement de t-shirt." << endl;
    tshirt = (tshirt == Couleur::ROUGE ? Couleur::BLEU : Couleur::ROUGE);
}

void AgentPlayer::resetMemory() {
    winRed = 0;
    winBlue = 0;
    history.clear();
    majority = tshirt;
}