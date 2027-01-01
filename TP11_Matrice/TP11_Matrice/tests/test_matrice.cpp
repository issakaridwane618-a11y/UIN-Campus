#include "matrice.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

template <typename Fonction>
void verifierInvalidArgument(Fonction&& action)
{
    bool rejetee = false;
    try {
        action();
    } catch (const std::invalid_argument&) {
        rejetee = true;
    }
    assert(rejetee);
}

void verifierProche(double obtenu, double attendu)
{
    assert(std::abs(obtenu - attendu) < 1e-9);
}

} // namespace

int main()
{
    const Matrice a{{1.0, 2.0}, {3.0, 4.0}};
    const Matrice b{{5.0, 6.0}, {7.0, 8.0}};

    assert(a.lignes() == 2 && a.colonnes() == 2);
    verifierProche(a(1, 0), 3.0);
    assert((a == Matrice{{1.0, 2.0}, {3.0, 4.0}}));

#if defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202211L
    Matrice accesCxx23{1, 1};
    accesCxx23[0, 0] = 7.0;
    verifierProche(accesCxx23(0, 0), 7.0);
#endif

    const Matrice somme = a + b;
    verifierProche(somme(0, 0), 6.0);
    verifierProche(somme(1, 1), 12.0);

    const Matrice difference = b - a;
    verifierProche(difference(0, 0), 4.0);
    verifierProche(difference(1, 1), 4.0);

    const Matrice scalaireDroite = a * 2.0;
    const Matrice scalaireGauche = 2.0 * a;
    assert(scalaireDroite == scalaireGauche);
    verifierProche(scalaireDroite(1, 1), 8.0);

    const Matrice produit = a * b;
    verifierProche(produit(0, 0), 19.0);
    verifierProche(produit(0, 1), 22.0);
    verifierProche(produit(1, 0), 43.0);
    verifierProche(produit(1, 1), 50.0);

    const Matrice transposee = a.transposee();
    verifierProche(transposee(0, 1), 3.0);
    verifierProche(transposee(1, 0), 2.0);

    Matrice accumulation{{1.0, 1.0}, {1.0, 1.0}};
    accumulation += a;
    verifierProche(accumulation(0, 1), 3.0);
    accumulation -= a;
    assert((accumulation == Matrice{{1.0, 1.0}, {1.0, 1.0}}));
    accumulation *= 3.0;
    verifierProche(accumulation(1, 1), 3.0);

    verifierInvalidArgument([] {
        const Matrice invalide{{1.0, 2.0}, {3.0}};
        (void)invalide;
    });
    verifierInvalidArgument([&] { (void)(a + Matrice{{1.0}}); });
    verifierInvalidArgument([&] { (void)(a * Matrice{{1.0, 2.0, 3.0}}); });

    bool depassementRejete = false;
    try {
        const Matrice tropGrande{std::numeric_limits<std::size_t>::max(), 2};
        (void)tropGrande;
    } catch (const std::length_error&) {
        depassementRejete = true;
    }
    assert(depassementRejete);

    const Matrice notes{
        {12.0, 15.0, 9.0},
        {14.0, 11.0, 16.0},
        {8.0, 10.0, 12.0},
        {17.0, 13.5, 15.0},
    };
    const Matrice coefficients{{4.0}, {3.0}, {2.0}};
    const Matrice moyennes = (notes * coefficients) * (1.0 / 9.0);
    verifierProche(moyennes(0, 0), 111.0 / 9.0);
    verifierProche(moyennes(1, 0), 121.0 / 9.0);
    verifierProche(moyennes(2, 0), 86.0 / 9.0);
    verifierProche(moyennes(3, 0), 138.5 / 9.0);

    std::ostringstream sortie;
    sortie << Matrice{{1.0, 2.0}, {3.0, 4.0}};
    const std::string texteAffiche = sortie.str();
    assert(std::count(texteAffiche.begin(), texteAffiche.end(), '\n') == 2);

    std::cout << "Tous les tests Matrice sont réussis.\n";
}
