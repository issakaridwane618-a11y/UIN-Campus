#include "matrice.hpp"

#include <iomanip>
#include <ostream>
#include <string>

std::size_t Matrice::nombreElements(std::size_t lignes, std::size_t colonnes)
{
    if (colonnes != 0 && lignes > std::numeric_limits<std::size_t>::max() / colonnes) {
        throw std::length_error("Matrice : dimensions trop grandes");
    }
    return lignes * colonnes;
}

Matrice::Matrice(std::size_t lignes, std::size_t colonnes, double valeur)
    : lignes_{lignes},
      colonnes_{colonnes},
      valeurs_(nombreElements(lignes, colonnes), valeur)
{
}

Matrice::Matrice(std::initializer_list<std::initializer_list<double>> lignes)
    : lignes_{lignes.size()},
      colonnes_{lignes.size() == 0 ? 0 : lignes.begin()->size()}
{
    valeurs_.reserve(nombreElements(lignes_, colonnes_));
    for (const auto& ligne : lignes) {
        if (ligne.size() != colonnes_) {
            throw std::invalid_argument(
                "Matrice : toutes les lignes doivent avoir la même longueur");
        }
        valeurs_.insert(valeurs_.end(), ligne.begin(), ligne.end());
    }
}

void Matrice::verifierMemesDimensions(const Matrice& autre) const
{
    if (lignes_ != autre.lignes_ || colonnes_ != autre.colonnes_) {
        throw std::invalid_argument(
            "Matrice : dimensions incompatibles (" + std::to_string(lignes_) + "x"
            + std::to_string(colonnes_) + " et " + std::to_string(autre.lignes_) + "x"
            + std::to_string(autre.colonnes_) + ")");
    }
}

Matrice& Matrice::operator+=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
    for (std::size_t k = 0; k < valeurs_.size(); ++k) {
        valeurs_[k] += autre.valeurs_[k];
    }
    return *this;
}

Matrice& Matrice::operator-=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
    for (std::size_t k = 0; k < valeurs_.size(); ++k) {
        valeurs_[k] -= autre.valeurs_[k];
    }
    return *this;
}

Matrice& Matrice::operator*=(double facteur) noexcept
{
    for (double& valeur : valeurs_) {
        valeur *= facteur;
    }
    return *this;
}

Matrice operator*(const Matrice& gauche, const Matrice& droite)
{
    if (gauche.colonnes_ != droite.lignes_) {
        throw std::invalid_argument(
            "Produit matriciel impossible : " + std::to_string(gauche.lignes_) + "x"
            + std::to_string(gauche.colonnes_) + " par "
            + std::to_string(droite.lignes_) + "x"
            + std::to_string(droite.colonnes_));
    }

    Matrice resultat{gauche.lignes_, droite.colonnes_};
    for (std::size_t i = 0; i < gauche.lignes_; ++i) {
        for (std::size_t j = 0; j < droite.colonnes_; ++j) {
            double somme = 0.0;
            for (std::size_t k = 0; k < gauche.colonnes_; ++k) {
                somme += gauche(i, k) * droite(k, j);
            }
            resultat(i, j) = somme;
        }
    }
    return resultat;
}

Matrice Matrice::transposee() const
{
    Matrice transposee{colonnes_, lignes_};
    for (std::size_t i = 0; i < lignes_; ++i) {
        for (std::size_t j = 0; j < colonnes_; ++j) {
            transposee(j, i) = (*this)(i, j);
        }
    }
    return transposee;
}

std::ostream& operator<<(std::ostream& flux, const Matrice& matrice)
{
    const auto drapeaux = flux.flags();
    const auto precision = flux.precision();
    const auto remplissage = flux.fill();

    flux << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < matrice.lignes(); ++i) {
        for (std::size_t j = 0; j < matrice.colonnes(); ++j) {
            flux << std::setw(8) << matrice(i, j);
        }
        flux << '\n';
    }

    flux.flags(drapeaux);
    flux.precision(precision);
    flux.fill(remplissage);
    return flux;
}
