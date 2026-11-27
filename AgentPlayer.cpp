#include "AgentPlayer.hpp"

AgentPlayer::AgentPlayer()
{
    tshirt = (rand() < RAND_MAX/2 ? Couleur::ROUGE : Couleur::BLEU);
}

Couleur AgentPlayer::getTshirtColor() {
    return tshirt;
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

void makeChoice() {
    if ((winRed > winBlue && tshirt == Couleur::BLEU) || (winRed < winBlue && tshirt == Couleur::ROUGE))
        changeTshirt();
}

void AgentPlayer::changeTshirt() {
    tshirt = (tshirt == Couleur::ROUGE ? Couleur::BLEU : Couleur::ROUGE);
}