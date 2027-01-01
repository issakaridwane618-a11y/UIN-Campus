#include "notificateur.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

int main()
{
    NotificateurSMS sms;
    assert(sms.nombreEnvois() == 0);
    sms.envoyer("+22790123456", "Résultats disponibles");
    assert(sms.nombreEnvois() == 1);

    bool messageVideRejete = false;
    try {
        sms.envoyer("+22790123456", "");
    } catch (const std::invalid_argument&) {
        messageVideRejete = true;
    }
    assert(messageVideRejete);
    assert(sms.nombreEnvois() == 1); // un envoi refusé ne compte pas

    bool numeroInvalideRejete = false;
    try {
        sms.envoyer("+22790ABC456", "Résultats disponibles");
    } catch (const std::invalid_argument&) {
        numeroInvalideRejete = true;
    }
    assert(numeroInvalideRejete);
    assert(sms.nombreEnvois() == 1);

    // 159 lettres ASCII + un é accentué + du texte : le caractère UTF-8 ne
    // doit pas être coupé par la limite SMS de 160 caractères.
    const std::string messageLong = std::string(159, 'a') + "é" + "fin";
    std::ostringstream sortieCapturee;
    std::streambuf* ancienneSortie = std::cout.rdbuf(sortieCapturee.rdbuf());
    sms.envoyer("+22790123456", messageLong);
    std::cout.rdbuf(ancienneSortie);
    assert(sortieCapturee.str().find(std::string(159, 'a') + "é\n")
           != std::string::npos);
    assert(sortieCapturee.str().find("fin") == std::string::npos);
    assert(sms.nombreEnvois() == 2);

    NotificateurCourriel courriel;
    assert(!courriel.accuseRecu("a.moussa@etudiant.uin.ne"));
    courriel.envoyer("a.moussa@etudiant.uin.ne", "Votre résultat est disponible");
    assert(courriel.nombreEnvois() == 1);
    assert(courriel.accuseRecu("a.moussa@etudiant.uin.ne"));
    assert(!courriel.accuseRecu("autre@etudiant.uin.ne"));

    Notificateur* polymorphe = &courriel;
    assert(dynamic_cast<const AvecAccuseReception*>(polymorphe) != nullptr);
    polymorphe = &sms;
    assert(dynamic_cast<const AvecAccuseReception*>(polymorphe) == nullptr);
}
