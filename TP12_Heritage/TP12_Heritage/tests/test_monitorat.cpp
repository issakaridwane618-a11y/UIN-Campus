#include "monitorat.hpp"

#include <cassert>
#include <iostream>

int main()
{
    heritage_virtuel::Moniteur moniteur{"Garba", "UIN-2026-042", 45'000, "INF201"};
    assert(moniteur.nom() == "Garba");
    assert(moniteur.matricule() == "UIN-2026-042");
    assert(moniteur.indemnite() == 45'000);

    composition::Etudiant etudiant{"Garba", "UIN-2026-042"};
    assert(!etudiant.estMoniteur());

    etudiant.signerContrat({.indemnite = 45'000, .ueEncadree = "INF201"});
    assert(etudiant.estMoniteur());
    assert(etudiant.monitorat()->indemnite == 45'000);
    assert(etudiant.monitorat()->ueEncadree == "INF201");

    etudiant.terminerContrat();
    assert(!etudiant.estMoniteur());
    assert(!etudiant.monitorat().has_value());

    std::cout << "Tous les tests du monitorat sont réussis.\n";
}
