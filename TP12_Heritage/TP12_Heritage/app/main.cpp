#include "monitorat.hpp"

#include <iostream>

int main()
{
    std::cout << "=== Partie A : héritage multiple sans base virtuelle ===\n";
    heritage_multiple::Moniteur premier{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::cout << "sizeof(Moniteur sans virtuel) = " << sizeof(premier) << " octets\n";
    // premier.nom() serait ambigu : il existe deux sous-objets Personne.

    std::cout << "\n=== Partie A : héritage virtuel ===\n";
    heritage_virtuel::Moniteur second{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::cout << "Nom sans ambiguïté : " << second.nom() << '\n';
    std::cout << "sizeof(Moniteur avec virtuel) = " << sizeof(second) << " octets\n";

    std::cout << "\n=== Partie B : composition ===\n";
    composition::Etudiant etudiant{"Garba", "UIN-2026-042"};
    std::cout << etudiant.nom() << " est moniteur ? "
              << (etudiant.estMoniteur() ? "oui" : "non") << '\n';

    etudiant.signerContrat({.indemnite = 45'000, .ueEncadree = "INF201"});
    if (etudiant.estMoniteur()) {
        const auto& contrat = *etudiant.monitorat();
        std::cout << etudiant.nom() << " encadre " << contrat.ueEncadree << " pour "
                  << contrat.indemnite << " F\n";
    }

    etudiant.terminerContrat();
    std::cout << "Après la fin du contrat, est moniteur ? "
              << (etudiant.estMoniteur() ? "oui" : "non") << '\n';
}
