#include "examen.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

template <typename Fonction>
void verifierRejet(Fonction&& action)
{
    bool rejetee = false;
    try {
        std::forward<Fonction>(action)();
    } catch (const std::invalid_argument&) {
        rejetee = true;
    }
    assert(rejetee);
}

} // namespace

int main()
{
    assert(Examen::nombrePlanifies() == 0);

    const auto a = Examen::planifier("INF201", "Amphi A",
                                     {.jour = 1, .debutMinutes = 8 * 60,
                                      .dureeMinutes = 120});
    const auto b = Examen::planifier("INF202", "Amphi A",
                                     {.jour = 1, .debutMinutes = 9 * 60,
                                      .dureeMinutes = 60});
    const auto adjacent = Examen::planifier("INF203", "Amphi A",
                                            {.jour = 1, .debutMinutes = 10 * 60,
                                             .dureeMinutes = 30});
    const auto autreSalle = Examen::planifier("MAT201", "Salle 12",
                                              {.jour = 1, .debutMinutes = 9 * 60,
                                               .dureeMinutes = 90});
    const auto autreJour = Examen::planifier("PHY201", "Amphi A",
                                             {.jour = 2, .debutMinutes = 9 * 60,
                                              .dureeMinutes = 90});

    assert(seChevauchent(a, b));
    assert(!seChevauchent(a, adjacent)); // Deux créneaux qui se touchent ne se chevauchent pas.
    assert(!seChevauchent(a, autreSalle));
    assert(!seChevauchent(a, autreJour));
    assert(Examen::nombrePlanifies() == 5);

    verifierRejet([] {
        (void)Examen::planifier("", "Amphi A",
                                {.jour = 1, .debutMinutes = 8 * 60,
                                 .dureeMinutes = 60});
    });
    verifierRejet([] {
        (void)Examen::planifier("INF204", "Amphi A",
                                {.jour = 7, .debutMinutes = 8 * 60,
                                 .dureeMinutes = 60});
    });
    verifierRejet([] {
        (void)Examen::planifier("INF205", "Amphi A",
                                {.jour = 1, .debutMinutes = 18 * 60,
                                 .dureeMinutes = 60});
    });
    verifierRejet([] {
        (void)Examen::planifier("INF206", "Amphi A",
                                {.jour = 1, .debutMinutes = 17 * 60,
                                 .dureeMinutes = 121});
    });

    assert(Examen::nombrePlanifies() == 5); // Les examens refusés ne sont pas comptés.

    const auto limite = Examen::planifier("FIN201", "Amphi B",
                                          {.jour = 6, .debutMinutes = 17 * 60,
                                           .dureeMinutes = 120});
    assert(limite.creneau().fin() == 19 * 60);
    assert(Examen::nombrePlanifies() == 6);

    std::cout << "Tous les tests Examen sont réussis.\n";
}
