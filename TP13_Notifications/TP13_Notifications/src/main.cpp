#include "notificateur.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    constexpr std::string_view message =
        "UIN : les résultats du semestre 1 sont disponibles sur votre espace.";

    const auto tenterEnvoi = [&](Notificateur& notificateur,
                                 std::string_view destinataire) {
        try {
            notificateur.envoyer(destinataire, message);
        } catch (const std::exception& erreur) {
            std::cerr << "Échec : " << erreur.what() << '\n';
        }
    };

    tenterEnvoi(*canaux[0], "+22790123456");
    tenterEnvoi(*canaux[0], "90123456"); // indicatif manquant
    tenterEnvoi(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenterEnvoi(*canaux[1], "adresse-invalide");

    std::cout << "\nStatistiques :\n";
    for (const auto& notificateur : canaux) {
        std::cout << "  " << notificateur->canal() << " : "
                  << notificateur->nombreEnvois() << " envoi(s)\n";
    }

    std::cout << "\nAccusés de réception :\n";
    for (const auto& notificateur : canaux) {
        if (const auto* suivi =
                dynamic_cast<const AvecAccuseReception*>(notificateur.get())) {
            std::cout << "  " << notificateur->canal() << " : reçu = "
                      << std::boolalpha
                      << suivi->accuseRecu("a.moussa@etudiant.uin.ne") << '\n';
        } else {
            std::cout << "  " << notificateur->canal()
                      << " : non pris en charge\n";
        }
    }
}
