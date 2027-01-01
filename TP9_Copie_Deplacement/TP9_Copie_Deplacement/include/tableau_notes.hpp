#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

// La classe gère directement un tableau dynamique pour démontrer la règle des cinq.
// Les deux paramètres sont utilisés uniquement pour comparer les variantes du TP.
template <bool AvecDeplacement, bool DeplacementNoexcept>
class BasicTableauNotes {
public:
    explicit BasicTableauNotes(std::size_t taille)
        : taille_{taille}, notes_{taille == 0 ? nullptr : new double[taille]{}}
    {
    }

    ~BasicTableauNotes() { delete[] notes_; }

    BasicTableauNotes(const BasicTableauNotes& autre)
        : taille_{autre.taille_},
          notes_{taille_ == 0 ? nullptr : new double[taille_]}
    {
        if (taille_ != 0) {
            std::copy_n(autre.notes_, taille_, notes_);
        }
        ++copies_;
    }

    // Le constructeur de déplacement reste nécessaire dans les parties A et B.
    BasicTableauNotes(BasicTableauNotes&& autre) noexcept(DeplacementNoexcept)
        requires(AvecDeplacement)
        : taille_{std::exchange(autre.taille_, 0)},
          notes_{std::exchange(autre.notes_, nullptr)}
    {
        ++deplacements_;
    }

#if defined(TABLEAU_NOTES_COPY_SWAP)
    // Partie B : une seule affectation par valeur couvre la copie et le déplacement.
    BasicTableauNotes& operator=(BasicTableauNotes autre) noexcept
    {
        swap(*this, autre);
        return *this;
    }
#else
    // Partie A : affectation par copie avec garantie forte en cas d'échec d'allocation.
    BasicTableauNotes& operator=(const BasicTableauNotes& autre)
    {
        if (this != &autre) {
            double* nouvelleCopie = autre.taille_ == 0 ? nullptr : new double[autre.taille_];
            if (autre.taille_ != 0) {
                std::copy_n(autre.notes_, autre.taille_, nouvelleCopie);
            }
            delete[] notes_;
            notes_ = nouvelleCopie;
            taille_ = autre.taille_;
        }
        return *this;
    }

    // Partie A : affectation par déplacement.
    BasicTableauNotes& operator=(BasicTableauNotes&& autre) noexcept(DeplacementNoexcept)
        requires(AvecDeplacement)
    {
        if (this != &autre) {
            delete[] notes_;
            taille_ = std::exchange(autre.taille_, 0);
            notes_ = std::exchange(autre.notes_, nullptr);
            ++deplacements_;
        }
        return *this;
    }
#endif

    [[nodiscard]] std::size_t taille() const noexcept { return taille_; }

    double& operator[](std::size_t index)
    {
        verifierIndex(index);
        return notes_[index];
    }

    const double& operator[](std::size_t index) const
    {
        verifierIndex(index);
        return notes_[index];
    }

    static void remettreCompteursAZero() noexcept
    {
        copies_ = 0;
        deplacements_ = 0;
    }

    [[nodiscard]] static std::size_t nombreCopies() noexcept { return copies_; }
    [[nodiscard]] static std::size_t nombreDeplacements() noexcept { return deplacements_; }

    friend void swap(BasicTableauNotes& gauche, BasicTableauNotes& droite) noexcept
    {
        using std::swap;
        swap(gauche.taille_, droite.taille_);
        swap(gauche.notes_, droite.notes_);
    }

private:
    void verifierIndex(std::size_t index) const
    {
        if (index >= taille_) {
            throw std::out_of_range("Indice de note hors limites");
        }
    }

    std::size_t taille_{};
    double* notes_{};

    inline static std::size_t copies_{};
    inline static std::size_t deplacements_{};
};

using TableauNotes = BasicTableauNotes<true, true>;
using TableauNotesDeplacementLent = BasicTableauNotes<true, false>;
using TableauNotesCopieSeulement = BasicTableauNotes<false, false>;

// Variante de référence correspondant à la règle du zéro : std::vector gère la mémoire.
class TableauNotesRegleZero {
public:
    explicit TableauNotesRegleZero(std::size_t taille) : notes_(taille, 0.0) {}

    [[nodiscard]] std::size_t taille() const noexcept { return notes_.size(); }

    double& operator[](std::size_t index) { return notes_.at(index); }
    const double& operator[](std::size_t index) const { return notes_.at(index); }

private:
    std::vector<double> notes_;
};
