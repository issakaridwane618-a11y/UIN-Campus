#include "examen.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main()
{
    std::vector<Examen> examens;

    const auto tenter = [&examens](std::string code, std::string salle,
                                   Examen::Creneau creneau) {
        try {
            examens.push_back(
                Examen::planifier(std::move(code), std::move(salle), creneau));
        } catch (const std::exception& erreur) {
            std::cout << "Refusé : " << erreur.what() << '\n';
        }
    };

    tenter("INF201", "Amphi A", {.jour = 1, .debutMinutes = 8 * 60, .dureeMinutes = 120});
    tenter("INF203", "Amphi A", {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("MAT201", "Salle 12", {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("PHY201", "Salle 12", {.jour = 7, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("ANG201", "Salle 12", {.jour = 2, .debutMinutes = 18 * 60, .dureeMinutes = 120});

    std::cout << "Examens planifiés : " << Examen::nombrePlanifies() << '\n';

    for (std::size_t i = 0; i < examens.size(); ++i) {
        for (std::size_t j = i + 1; j < examens.size(); ++j) {
            if (seChevauchent(examens[i], examens[j])) {
                std::cout << "Conflit en " << examens[i].salle() << " : "
                          << examens[i].codeUE() << " et " << examens[j].codeUE() << '\n';
            }
        }
    }
}
