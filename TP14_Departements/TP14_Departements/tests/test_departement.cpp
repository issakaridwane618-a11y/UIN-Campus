#include "departement.hpp"

#include <cassert>
#include <memory>
#include <sstream>
#include <string>

int main()
{
    auto departement = uin::Departement::creer("Informatique");
    uin::Filiere& filiere = departement->ouvrirFiliere("Génie logiciel");
    const std::string descriptionAvant = filiere.description();
    assert(descriptionAvant.find("Informatique") != std::string::npos);
    assert(descriptionAvant.find("poste vacant") != std::string::npos);

    std::weak_ptr<const uin::Enseignant> observateurResponsable;
    {
        const auto responsable = departement->recruter("Dr Moussa");
        assert(responsable.use_count() == 2); // le local et le département
        filiere.designerResponsable(responsable);
        observateurResponsable = responsable;
        assert(filiere.description().find("Dr Moussa") != std::string::npos);
    } // Le shared_ptr local part, mais le département possède encore l'objet.
    assert(!observateurResponsable.expired());
    assert(departement->nombreEnseignants() == 1);

    // L'ajout d'une autre filière ne déplace pas l'objet de la première :
    // vector déplace les unique_ptr, pas les filières elles-mêmes.
    uin::Filiere* adresseStable = &filiere;
    (void)departement->ouvrirFiliere("Réseaux");
    assert(adresseStable == &filiere);
    assert(departement->nombreFilieres() == 2);

    departement->seSeparerDe("Dr Moussa");
    assert(departement->nombreEnseignants() == 0);
    assert(observateurResponsable.expired());
    assert(filiere.description().find("poste vacant") != std::string::npos);

    std::ostringstream rendu;
    departement->afficher(rendu);
    assert(rendu.str().find("Département Informatique") != std::string::npos);
    assert(rendu.str().find("poste vacant") != std::string::npos);
}
