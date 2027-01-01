#include "monitorat.hpp"

#include <iostream>
#include <utility>

namespace heritage_multiple {

Personne::Personne(std::string nom) : nom_{std::move(nom)}
{
    std::cout << " Personne(" << nom_ << ")\n";
}

Etudiant::Etudiant(std::string nom, std::string matricule)
    : Personne{std::move(nom)}, matricule_{std::move(matricule)}
{
    std::cout << " Etudiant(" << matricule_ << ")\n";
}

Employe::Employe(std::string nom, long long indemnite)
    : Personne{std::move(nom)}, indemnite_{indemnite}
{
    std::cout << " Employe(" << indemnite_ << " F)\n";
}

Moniteur::Moniteur(std::string nom, std::string matricule, long long indemnite,
                   std::string ueEncadree)
    : Etudiant{nom, std::move(matricule)},
      Employe{nom, indemnite},
      ueEncadree_{std::move(ueEncadree)}
{
    std::cout << " Moniteur(" << ueEncadree_ << ")\n";
}

} // namespace heritage_multiple

namespace heritage_virtuel {

Personne::Personne(std::string nom) : nom_{std::move(nom)}
{
    std::cout << " Personne(" << nom_ << ")\n";
}

Etudiant::Etudiant(std::string nom, std::string matricule)
    : Personne{std::move(nom)}, matricule_{std::move(matricule)}
{
    std::cout << " Etudiant(" << matricule_ << ")\n";
}

Employe::Employe(std::string nom, long long indemnite)
    : Personne{std::move(nom)}, indemnite_{indemnite}
{
    std::cout << " Employe(" << indemnite_ << " F)\n";
}

Moniteur::Moniteur(std::string nom, std::string matricule, long long indemnite,
                   std::string ueEncadree)
    : Personne{nom},
      Etudiant{nom, std::move(matricule)},
      Employe{nom, indemnite},
      ueEncadree_{std::move(ueEncadree)}
{
    std::cout << " Moniteur(" << ueEncadree_ << ")\n";
}

} // namespace heritage_virtuel

namespace composition {

Personne::Personne(std::string nom) : nom_{std::move(nom)}
{
    std::cout << " Personne(" << nom_ << ")\n";
}

Etudiant::Etudiant(std::string nom, std::string matricule)
    : Personne{std::move(nom)}, matricule_{std::move(matricule)}
{
}

void Etudiant::signerContrat(ContratMonitorat contrat)
{
    monitorat_ = std::move(contrat);
}

void Etudiant::terminerContrat() noexcept
{
    monitorat_.reset();
}

} // namespace composition
