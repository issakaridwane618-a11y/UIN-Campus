#pragma once

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iosfwd>
#include <limits>
#include <stdexcept>
#include <vector>

class Matrice {
public:
    Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);
    Matrice(std::initializer_list<std::initializer_list<double>> lignes);

    [[nodiscard]] std::size_t lignes() const noexcept { return lignes_; }
    [[nodiscard]] std::size_t colonnes() const noexcept { return colonnes_; }

    double& operator()(std::size_t i, std::size_t j)
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }

    const double& operator()(std::size_t i, std::size_t j) const
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }

#if defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202211L
    double& operator[](std::size_t i, std::size_t j) { return (*this)(i, j); }
    const double& operator[](std::size_t i, std::size_t j) const { return (*this)(i, j); }
#endif

    Matrice& operator+=(const Matrice& autre);
    Matrice& operator-=(const Matrice& autre);
    Matrice& operator*=(double facteur) noexcept;

    friend Matrice operator+(Matrice gauche, const Matrice& droite)
    {
        gauche += droite;
        return gauche;
    }

    friend Matrice operator-(Matrice gauche, const Matrice& droite)
    {
        gauche -= droite;
        return gauche;
    }

    friend Matrice operator*(Matrice matrice, double facteur)
    {
        matrice *= facteur;
        return matrice;
    }

    friend Matrice operator*(double facteur, Matrice matrice)
    {
        matrice *= facteur;
        return matrice;
    }

    friend Matrice operator*(const Matrice& gauche, const Matrice& droite);

    friend bool operator==(const Matrice&, const Matrice&) = default;

    [[nodiscard]] Matrice transposee() const;

    friend std::ostream& operator<<(std::ostream& flux, const Matrice& matrice);

private:
    [[nodiscard]] static std::size_t nombreElements(std::size_t lignes,
                                                    std::size_t colonnes);
    void verifierMemesDimensions(const Matrice& autre) const;

    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<double> valeurs_;
};
