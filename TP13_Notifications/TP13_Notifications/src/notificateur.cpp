#include "notificateur.hpp"

#include <iostream>
#include <stdexcept>

namespace {

/// Retourne le préfixe de texte UTF-8 contenant au plus maxCaracteres points de code.
/// Le TP utilise des chaînes UTF-8 valides ; les caractères accentués comptent donc
/// comme un caractère chacun, même s'ils occupent plusieurs octets.
std::string_view prefixeUtf8(std::string_view texte, std::size_t maxCaracteres)
{
    std::size_t position = 0;
    std::size_t caracteres = 0;

    while (position < texte.size() && caracteres < maxCaracteres) {
        const auto premierOctet = static_cast<unsigned char>(texte[position]);
        std::size_t longueur = 1;

        if ((premierOctet & 0xE0U) == 0xC0U) {
            longueur = 2;
        } else if ((premierOctet & 0xF0U) == 0xE0U) {
            longueur = 3;
        } else if ((premierOctet & 0xF8U) == 0xF0U) {
            longueur = 4;
        }

        // Ne jamais couper au milieu d'une séquence UTF-8 finale incomplète.
        if (position + longueur > texte.size()) {
            break;
        }
        position += longueur;
        ++caracteres;
    }

    return texte.substr(0, position);
}

} // namespace

void Notificateur::envoyer(std::string_view destinataire, std::string_view message)
{
    if (message.empty()) {
        throw std::invalid_argument("Message vide");
    }
    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument("Destinataire invalide pour " + std::string(canal())
                                    + " : " + std::string(destinataire));
    }

    // Le compteur ne change que si la transmission s'est terminée normalement.
    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(std::string_view numero) const
{
    constexpr std::string_view indicatif = "+227";
    constexpr std::size_t longueurNumeroNational = 8;

    if (numero.size() != indicatif.size() + longueurNumeroNational
        || !numero.starts_with(indicatif)) {
        return false;
    }

    for (const char chiffre : numero.substr(indicatif.size())) {
        if (chiffre < '0' || chiffre > '9') {
            return false;
        }
    }
    return true;
}

void NotificateurSMS::transmettre(std::string_view numero, std::string_view message)
{
    constexpr std::size_t longueurMax = 160;
    std::cout << "[SMS -> " << numero << "] "
              << prefixeUtf8(message, longueurMax) << '\n';
}

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const
{
    const std::size_t arobase = adresse.find('@');
    return arobase != std::string_view::npos && arobase > 0
        && adresse.find('.', arobase) != std::string_view::npos;
}

void NotificateurCourriel::transmettre(std::string_view adresse, std::string_view message)
{
    dernierDestinataire_ = adresse;
    std::cout << "[Courriel -> " << adresse << "] " << message << '\n';
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const
{
    // Simulation : le dernier courriel envoyé est considéré comme reçu.
    return adresse == dernierDestinataire_;
}
