#include "departement.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <utility>

namespace uin {

Enseignant::Enseignant(std::string nom) : nom_{std::move(nom)}
{
}

Enseignant::~Enseignant()
{
    std::cout << "(départ de " << nom_ << ")\n";
}

Filiere::Filiere(std::string nom, std::weak_ptr<const Departement> departement)
    : nom_{std::move(nom)}, departement_{std::move(departement)}
{
}

void Filiere::designerResponsable(std::weak_ptr<const Enseignant> responsable)
{
    responsable_ = std::move(responsable);
}

std::string Filiere::description() const
{
    const std::shared_ptr<const Departement> departement = departement_.lock();
    const std::shared_ptr<const Enseignant> responsable = responsable_.lock();

    const std::string nomDepartement = departement ? departement->nom() : "sans département";
    const std::string nomResponsable = responsable ? responsable->nom() : "poste vacant";
    return "Filière " + nom_ + " (" + nomDepartement + ") — responsable : " + nomResponsable;
}

std::shared_ptr<Departement> Departement::creer(std::string nom)
{
    // Le constructeur privé empêche make_shared d'y accéder ; cette fabrique est
    // l'unique endroit où l'allocation directe est nécessaire.
    return std::shared_ptr<Departement>(new Departement{std::move(nom)});
}

Departement::Departement(std::string nom) : nom_{std::move(nom)}
{
}

std::shared_ptr<const Enseignant> Departement::recruter(std::string nom)
{
    auto enseignant = std::make_shared<const Enseignant>(std::move(nom));
    enseignants_.push_back(enseignant);
    return enseignant;
}

void Departement::seSeparerDe(std::string_view nom)
{
    std::erase_if(enseignants_, [nom](const auto& enseignant) {
        return std::string_view{enseignant->nom()} == nom;
    });
}

Filiere& Departement::ouvrirFiliere(std::string nom)
{
    filieres_.push_back(std::make_unique<Filiere>(std::move(nom), weak_from_this()));
    return *filieres_.back();
}

void Departement::afficher(std::ostream& sortie) const
{
    sortie << "Département " << nom_ << " : " << enseignants_.size()
           << " enseignant(s)\n";
    for (const auto& filiere : filieres_) {
        sortie << "  " << filiere->description() << '\n';
    }
}

} // namespace uin
