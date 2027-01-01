#include "examen.hpp"

#include <stdexcept>
#include <utility>

namespace {

constexpr int heure(int valeur)
{
    return valeur * 60;
}

} // namespace

Examen::Examen(std::string codeUE, std::string salle, Creneau creneau)
    : codeUE_{std::move(codeUE)}, salle_{std::move(salle)}, creneau_{creneau}
{
}

Examen Examen::planifier(std::string codeUE, std::string salle, Creneau creneau)
{
    if (codeUE.empty() || salle.empty()) {
        throw std::invalid_argument("Examen : code d'UE et salle obligatoires");
    }
    if (creneau.jour < 1 || creneau.jour > 6) {
        throw std::invalid_argument("Examen : jour attendu entre 1 (lundi) et 6 (samedi)");
    }
    if (creneau.debutMinutes < heure(7) || creneau.debutMinutes > heure(17)) {
        throw std::invalid_argument("Examen : début attendu entre 7 h et 17 h");
    }
    if (creneau.dureeMinutes < 30 || creneau.dureeMinutes > heure(4)) {
        throw std::invalid_argument("Examen : durée attendue entre 30 min et 4 h");
    }
    if (creneau.fin() > heure(19)) {
        throw std::invalid_argument("Examen : l'épreuve doit se terminer au plus tard à 19 h");
    }

    Examen examen{std::move(codeUE), std::move(salle), creneau};
    ++nombrePlanifies_;
    return examen;
}

int Examen::nombrePlanifies() noexcept
{
    return nombrePlanifies_;
}
