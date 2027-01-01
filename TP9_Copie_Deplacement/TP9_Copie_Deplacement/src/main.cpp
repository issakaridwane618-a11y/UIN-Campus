#include "tableau_notes.hpp"

#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);
static_assert(std::is_copy_constructible_v<TableauNotesDeplacementLent>);
static_assert(!std::is_nothrow_move_constructible_v<TableauNotesDeplacementLent>);
static_assert(std::is_copy_constructible_v<TableauNotesCopieSeulement>);
static_assert(!std::is_nothrow_move_constructible_v<TableauNotesCopieSeulement>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotesRegleZero>);

void testerTableauNotes()
{
    TableauNotes original{3};
    original[0] = 12.0;
    original[1] = 15.0;
    original[2] = 9.0;

    TableauNotes copie = original; // Constructeur de copie : copie profonde.
    copie[0] = 20.0;
    assert(original[0] == 12.0);

    TableauNotes affectation{1};
    affectation = original; // Affectation par copie.
    assert(affectation.taille() == 3 && affectation[2] == 9.0);

    affectation = affectation; // Auto-affectation par copie.
    assert(affectation.taille() == 3 && affectation[2] == 9.0);

    TableauNotes deplacee = std::move(copie); // Constructeur de déplacement.
    assert(deplacee.taille() == 3 && copie.taille() == 0);

    TableauNotes destination{2};
    destination = std::move(deplacee); // Affectation par déplacement.
    assert(destination.taille() == 3 && deplacee.taille() == 0);

    TableauNotes* memeObjet = &destination;
    destination = std::move(*memeObjet); // L'auto-déplacement reste sûr.
    assert(destination.taille() == 3 && destination[0] == 20.0);

    std::vector<TableauNotes> tableaux;
    for (int i = 0; i < 100; ++i) {
        tableaux.push_back(TableauNotes{50}); // Déclenche plusieurs réallocations.
    }
    assert(tableaux.size() == 100);
    assert(tableaux.front().taille() == 50);

    std::cout << "Tests fonctionnels réussis : copie profonde, affectations, "
                 "déplacements, auto-affectation et réallocations.\n";
}

template <typename TypeTableau>
void mesurer(const char* nom, std::size_t nombreTableaux, std::size_t nombreNotes)
{
    if constexpr (requires { TypeTableau::remettreCompteursAZero(); }) {
        TypeTableau::remettreCompteursAZero();
    }

    const auto debut = std::chrono::steady_clock::now();
    std::vector<TypeTableau> tableaux;
    for (std::size_t i = 0; i < nombreTableaux; ++i) {
        tableaux.push_back(TypeTableau{nombreNotes});
    }
    const auto fin = std::chrono::steady_clock::now();

    // Lire quelques valeurs empêche de mesurer uniquement une allocation inutilisée.
    double controle = 0.0;
    for (const auto& tableau : tableaux) {
        if (tableau.taille() != 0) {
            controle += tableau[0] + tableau[tableau.taille() - 1];
        }
    }

    const auto millisecondes =
        std::chrono::duration<double, std::milli>(fin - debut).count();
    std::cout << std::left << std::setw(40) << nom << std::right << std::fixed
              << std::setprecision(2) << millisecondes << " ms";

    if constexpr (requires { TypeTableau::nombreCopies(); }) {
        std::cout << " | copies : " << TypeTableau::nombreCopies()
                  << " | déplacements : " << TypeTableau::nombreDeplacements();
    }
    std::cout << " | contrôle : " << controle << '\n';
}

void lancerMesures()
{
    constexpr std::size_t nombreTableaux = 1'000;
    constexpr std::size_t nombreNotes = 10'000;

    std::cout << "Mesure de " << nombreTableaux << " tableaux de " << nombreNotes
              << " notes, sans reserve()\n\n";
    mesurer<TableauNotes>("Déplacement noexcept", nombreTableaux, nombreNotes);
    mesurer<TableauNotesDeplacementLent>("Déplacement sans noexcept", nombreTableaux,
                                         nombreNotes);
    mesurer<TableauNotesCopieSeulement>("Copie seulement", nombreTableaux, nombreNotes);
    mesurer<TableauNotesRegleZero>("std::vector<double> (règle du zéro)",
                                   nombreTableaux, nombreNotes);
}

int main(int argc, char* argv[])
{
    if (argc > 1 && std::string_view{argv[1]} == "--bench") {
        lancerMesures();
        return 0;
    }

    testerTableauNotes();
    std::cout << "Pour lancer la partie C : ./tp9 --bench\n";
}
