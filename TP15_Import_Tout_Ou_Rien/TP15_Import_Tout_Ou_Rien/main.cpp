#include <algorithm>
#include <cmath>
#include <expected>
#include <format>
#include <iostream>
#include <memory>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct SaisieNote {
    std::string matricule;
    std::string codeUE;
    double note{};
};

namespace {
std::string_view rogner(std::string_view s) {
    constexpr std::string_view espaces = " \t\n\r\f\v";
    const auto debut = s.find_first_not_of(espaces);
    if (debut == std::string_view::npos) return {};
    const auto fin = s.find_last_not_of(espaces);
    return s.substr(debut, fin - debut + 1);
}

std::expected<double, std::string> lireReel(std::string_view texte) {
    texte = rogner(texte);
    if (texte.empty()) {
        return std::unexpected("note manquante");
    }

    std::string copie{texte};
    for (char& c : copie) {
        if (c == ',') c = '.';
    }

    std::istringstream flux{copie};
    double valeur{};
    char reste{};
    if (!(flux >> valeur) || (flux >> reste)) {
        return std::unexpected(std::format("note illisible : « {} »", texte));
    }
    if (!std::isfinite(valeur)) {
        return std::unexpected(std::format("note non finie : « {} »", texte));
    }
    return valeur;
}
} // namespace

std::expected<SaisieNote, std::string> analyserLigne(std::string_view ligne) {
    const auto p1 = ligne.find(';');
    if (p1 == std::string_view::npos) {
        return std::unexpected("format attendu : matricule;codeUE;note");
    }

    const auto p2 = ligne.find(';', p1 + 1);
    if (p2 == std::string_view::npos ||
        ligne.find(';', p2 + 1) != std::string_view::npos) {
        return std::unexpected("format attendu : matricule;codeUE;note");
    }

    const auto matricule = rogner(ligne.substr(0, p1));
    const auto codeUE = rogner(ligne.substr(p1 + 1, p2 - p1 - 1));
    const auto texteNote = rogner(ligne.substr(p2 + 1));

    if (matricule.empty() || codeUE.empty()) {
        return std::unexpected("matricule ou code d'UE manquant");
    }

    auto note = lireReel(texteNote);
    if (!note) return std::unexpected(note.error());

    if (*note < 0.0 || *note > 20.0) {
        return std::unexpected(std::format("note hors barème : {}", *note));
    }

    return SaisieNote{std::string{matricule}, std::string{codeUE}, *note};
}

class ImportInvalide : public std::runtime_error {
public:
    explicit ImportInvalide(std::vector<std::string> erreurs)
        : std::runtime_error{
              std::format("import refusé : {} ligne(s) invalide(s)", erreurs.size())},
          erreurs_{std::make_shared<const std::vector<std::string>>(std::move(erreurs))} {}

    [[nodiscard]] const std::vector<std::string>& erreurs() const noexcept {
        return *erreurs_;
    }

private:
    // Le shared_ptr rend la copie de l'exception non levante.
    std::shared_ptr<const std::vector<std::string>> erreurs_;
};

class Carnet {
public:
    // Garantie forte : si une étape échoue, le carnet garde son état précédent.
    void importer(std::span<const std::string> lignes) {
        std::vector<SaisieNote> nouvelles;
        std::vector<std::string> erreurs;

        // Étape 1 : analyser toutes les lignes et collecter toutes les erreurs.
        for (std::size_t i = 0; i < lignes.size(); ++i) {
            auto saisie = analyserLigne(lignes[i]);
            if (saisie) {
                nouvelles.push_back(std::move(*saisie));
            } else {
                erreurs.push_back(std::format("ligne {} : {}", i + 1, saisie.error()));
            }
        }

        if (!erreurs.empty()) {
            throw ImportInvalide{std::move(erreurs)};
        }

        // Étape 2 : construire le nouvel état dans une copie indépendante.
        auto resultat = saisies_;
        resultat.reserve(resultat.size() + nouvelles.size());
        for (auto& saisie : nouvelles) {
            resultat.push_back(std::move(saisie));
        }

        // Étape 3 : commit sans exception (swap des vecteurs avec allocateur standard).
        saisies_.swap(resultat);
    }

    [[nodiscard]] std::size_t taille() const noexcept {
        return saisies_.size();
    }

    [[nodiscard]] const std::vector<SaisieNote>& notes() const noexcept {
        return saisies_;
    }

private:
    std::vector<SaisieNote> saisies_;
};

int main() {
    Carnet carnet;

    const std::vector<std::string> fichier1{
        "UIN-2026-001;INF201;14,5",
        "UIN-2026-002;INF201;abc",
        "UIN-2026-003;INF201;25",
        "UIN-2026-004;INF201"
    };

    const std::vector<std::string> fichier2{
        "UIN-2026-001;INF201;14,5",
        "UIN-2026-002;INF201;11",
        "UIN-2026-003;INF203;16.25"
    };

    for (const auto* fichier : {&fichier1, &fichier2}) {
        try {
            carnet.importer(*fichier);
            std::cout << std::format(
                "Import réussi : {} note(s) dans le carnet\n", carnet.taille());
        } catch (const ImportInvalide& e) {
            std::cout << e.what() << '\n';
            for (const auto& erreur : e.erreurs()) {
                std::cout << "  - " << erreur << '\n';
            }
            std::cout << "Le carnet contient toujours " << carnet.taille()
                      << " note(s)\n";
        } catch (const std::exception& e) {
            std::cerr << "Erreur inattendue : " << e.what() << '\n';
            return 1;
        }
    }

    return 0;
}
