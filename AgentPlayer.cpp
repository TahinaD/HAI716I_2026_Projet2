#include "AgentPlayer.hpp"

AgentPlayer::AgentPlayer(int givenPlayerID, Regle ruleToFollow)
    : playerID {givenPlayerID}
    , rule {ruleToFollow}
{
    tshirt = (rand() < RAND_MAX/2 ? Couleur::ROUGE : Couleur::BLEU);
    majority = tshirt;
    cout << "Joueur " << getName() << ", regle : ";
    cout << (rule == Regle::SIMPLEMAJORITY ? "majorite simple." : "plus grande recompense cummulee.") << endl;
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
    if (couleur == tshirt && couleur == Couleur::ROUGE)
        winRed++;
    if (couleur == tshirt && couleur == Couleur::BLEU)
        winBlue++;
    seenColors[couleur] = couleur;
    history.push(couleur);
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

void AgentPlayer::followRule() {
    switch(rule) {
		case Regle::SIMPLEMAJORITY:
			followSimpleMajority();
		break;
		case Regle::MOSTREWARDING:
			followMostRewarding();
		break;
	}
}

void AgentPlayer::changeTshirt() {
    cout << "Joueur " << getName() << ", " << "regle : ";
    cout << (rule == Regle::SIMPLEMAJORITY ? "majorite simple" : "plus grande recompense cummulee");
    cout << " : changement de t-shirt." << endl;
    tshirt = (tshirt == Couleur::ROUGE ? Couleur::BLEU : Couleur::ROUGE);
}