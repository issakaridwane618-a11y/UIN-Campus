#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// TP 8 - Constructeurs et destructeurs
// Projet pédagogique C++20 : observer le cycle de vie des objets.

class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)} {
        std::cout << "+ construction de " << nom_ << '\n';
    }

    // Copie volontairement visible pour les expériences avec vector.
    Traceur(const Traceur& autre) : nom_{autre.nom_} {
        std::cout << " copie de " << nom_ << '\n';
    }

    ~Traceur() {
        std::cout << "- destruction de " << nom_ << '\n';
    }

private:
    std::string nom_;
};

class Salle {
public:
    Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} {
        std::cout << "Salle prête\n";
    }

    ~Salle() {
        std::cout << "Salle fermée\n";
    }

private:
    Traceur tableau_;
    Traceur projecteur_;
};

class Fragile {
public:
    explicit Fragile(bool echouer)
        : premier_{"premier"}, second_{"second"} {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }

    ~Fragile() {
        std::cout << " corps du destructeur de Fragile\n";
    }

private:
    Traceur premier_;
    Traceur second_;
};

void experienceA1() {
    std::cout << "\n========== PARTIE A1 : SALLE ==========\n";
    {
        Salle salle;
        std::cout << "cours\n";
    }
}

void experienceA4() {
    std::cout << "\n========== PARTIE A4 : UNIQUE_PTR ==========\n";
    {
        auto p = std::make_unique<Traceur>("dynamique");
        std::cout << "L'objet existe tant que p est vivant.\n";
    }
    std::cout << "p est sorti du bloc : destruction automatique.\n";
}

void experienceB() {
    std::cout << "\n========== PARTIE B1 : CONSTRUCTION QUI ECHOUE ==========\n";
    try {
        Fragile f{true};
    } catch (const std::exception& e) {
        std::cout << "exception : " << e.what() << '\n';
    }

    std::cout << "\n========== PARTIE B2 : CONSTRUCTION REUSSIE ==========\n";
    try {
        Fragile f{false};
        std::cout << "Objet Fragile construit avec succès.\n";
    } catch (const std::exception& e) {
        std::cout << "exception : " << e.what() << '\n';
    }
}

void variante1() {
    std::cout << "\n--- Variante 1 : push_back sans reserve ---\n";
    std::vector<Traceur> v;
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
}

void variante2() {
    std::cout << "\n--- Variante 2 : push_back avec reserve(3) ---\n";
    std::vector<Traceur> v;
    v.reserve(3);
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
}

void variante3() {
    std::cout << "\n--- Variante 3 : emplace_back sans reserve ---\n";
    std::vector<Traceur> v;
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

void variante4() {
    std::cout << "\n--- Variante 4 : emplace_back avec reserve(3) ---\n";
    std::vector<Traceur> v;
    v.reserve(3);
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

void experienceC() {
    std::cout << "\n========== PARTIE C : VECTOR ==========\n";
    variante1();
    variante2();
    variante3();
    variante4();
    std::cout << "\nComparez les lignes 'copie de' dans les quatre variantes.\n";
}

int main() {
    std::cout << "TP 8 - Observer le cycle de vie des objets\n";
    experienceA1();
    experienceA4();
    experienceB();
    experienceC();

    std::cout << "\nFin du TP 8.\n";
    return 0;
}

/*
PARTIE A2 :
    const Traceur& ref = Traceur{"prolonge"};
    // La durée de vie du temporaire est prolongée jusqu'à la fin de vie de ref.
    // En revanche, Traceur& ref2 = Traceur{"interdit"}; ne compile pas :
    // une référence non const ne peut pas se lier à ce temporaire.

PARTIE A3 (NE PAS DECOMMENTER dans l'exécution normale) :
    auto* fuite = new Traceur{"fuite"};
    // Sans delete fuite, le destructeur ne sera pas appelé et il y aura une fuite.
    // Pour tester, compiler avec un outil de détection de fuites (ex. AddressSanitizer
    // sur une configuration compatible), puis exécuter le programme.
*/
