#include "departement.hpp"

#include <iostream>
#include <memory>

int main()
{
    auto departement = uin::Departement::creer("Mathématiques-Informatique");

    uin::Filiere& informatique = departement->ouvrirFiliere("Informatique");
    uin::Filiere& mathematiques = departement->ouvrirFiliere("Mathématiques");

    {
        const auto garba = departement->recruter("Dr Garba");
        const auto issa = departement->recruter("Pr Issa");

        informatique.designerResponsable(garba);
        mathematiques.designerResponsable(issa);

        std::cout << "Dr Garba est partagé par " << garba.use_count()
                  << " shared_ptr\n";
    } // Les pointeurs locaux disparaissent ; le département garde les enseignants.

    departement->afficher(std::cout);

    std::cout << "\nDr Garba quitte le département :\n";
    departement->seSeparerDe("Dr Garba");
    departement->afficher(std::cout);
}
