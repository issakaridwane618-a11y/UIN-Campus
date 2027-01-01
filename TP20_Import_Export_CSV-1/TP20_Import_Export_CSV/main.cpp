#include <algorithm>
#include <charconv>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include <expected>

namespace fs = std::filesystem;

struct NoteCsv {
    std::string matricule;
    std::string nom;
    std::string codeUE;
    double note{};
};

struct ResultatLecture {
    std::vector<NoteCsv> notes;
    std::vector<std::string> erreurs;
};

constexpr std::string_view BOM = "\xEF\xBB\xBF";
constexpr std::string_view EN_TETE = "matricule;nom;ue;note";

std::string champCsv(std::string_view valeur)
{
    const bool proteger = valeur.find_first_of(";\"\r\n") != std::string_view::npos;
    if (!proteger) return std::string{valeur};

    std::string resultat{"\""};
    for (char c : valeur) {
        if (c == '"') resultat += "\"\"";
        else resultat += c;
    }
    resultat += '"';
    return resultat;
}

std::string reelCsv(double valeur)
{
    if (!std::isfinite(valeur)) {
        throw std::invalid_argument("Une note doit être un nombre fini");
    }
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux << std::fixed << std::setprecision(2) << valeur;
    std::string resultat = flux.str();
    std::replace(resultat.begin(), resultat.end(), '.', ',');
    return resultat;
}

// Découpe une ligne CSV en respectant les champs entre guillemets
// et les guillemets doublés ("").
std::expected<std::vector<std::string>, std::string>
decouperCsv(std::string_view ligne)
{
    std::vector<std::string> champs;
    std::string champ;
    bool entreGuillemets = false;
    bool guillemetFerme = false;

    for (std::size_t i = 0; i < ligne.size(); ++i) {
        const char c = ligne[i];

        if (entreGuillemets) {
            if (c == '"') {
                if (i + 1 < ligne.size() && ligne[i + 1] == '"') {
                    champ += '"';
                    ++i;
                } else {
                    entreGuillemets = false;
                    guillemetFerme = true;
                }
            } else {
                champ += c;
            }
            continue;
        }

        if (c == ';') {
            champs.push_back(std::move(champ));
            champ.clear();
            guillemetFerme = false;
        } else if (c == '"') {
            if (!champ.empty() || guillemetFerme) {
                return std::unexpected("guillemet inattendu");
            }
            entreGuillemets = true;
        } else {
            if (guillemetFerme) {
                return std::unexpected("caractère après le guillemet fermant");
            }
            champ += c;
        }
    }

    if (entreGuillemets) {
        return std::unexpected("guillemet non fermé");
    }
    champs.push_back(std::move(champ));
    return champs;
}

std::expected<NoteCsv, std::string> analyserNote(std::string_view ligne)
{
    auto champs = decouperCsv(ligne);
    if (!champs) return std::unexpected(champs.error());

    if (champs->size() != 4) {
        return std::unexpected("4 champs attendus, " +
                               std::to_string(champs->size()) + " trouvés");
    }

    for (std::size_t i = 0; i < 3; ++i) {
        if ((*champs)[i].empty()) {
            return std::unexpected("champ obligatoire vide");
        }
    }

    std::string texteNote = (*champs)[3];
    std::replace(texteNote.begin(), texteNote.end(), ',', '.');

    std::istringstream flux{texteNote};
    flux.imbue(std::locale::classic());
    double note{};
    char reste{};
    if (!(flux >> note) || (flux >> reste) || !std::isfinite(note)) {
        return std::unexpected("note illisible : " + (*champs)[3]);
    }
    if (note < 0.0 || note > 20.0) {
        return std::unexpected("note hors barème : " + (*champs)[3]);
    }

    return NoteCsv{(*champs)[0], (*champs)[1], (*champs)[2], note};
}

void ecrireCsv(const fs::path& chemin, const std::vector<NoteCsv>& notes)
{
    std::string contenu{BOM};
    contenu += EN_TETE;
    contenu += '\n';

    for (const auto& n : notes) {
        if (n.matricule.empty() || n.nom.empty() || n.codeUE.empty()) {
            throw std::invalid_argument("Les champs matricule, nom et codeUE sont obligatoires");
        }
        if (!std::isfinite(n.note) || n.note < 0.0 || n.note > 20.0) {
            throw std::invalid_argument("Note hors barème pour " + n.matricule);
        }
        contenu += champCsv(n.matricule) + ";" + champCsv(n.nom) + ";" +
                   champCsv(n.codeUE) + ";" + reelCsv(n.note) + "\n";
    }

    fs::path temporaire = chemin;
    temporaire += ".tmp";

    {
        std::ofstream flux{temporaire, std::ios::binary | std::ios::trunc};
        if (!flux) {
            throw std::runtime_error("Impossible de créer " + temporaire.string());
        }
        flux.write(contenu.data(), static_cast<std::streamsize>(contenu.size()));
        flux.close();
        if (!flux) {
            std::error_code ec;
            fs::remove(temporaire, ec);
            throw std::runtime_error("Échec de l'écriture de " + temporaire.string());
        }
    }

    std::error_code ec;
    fs::rename(temporaire, chemin, ec);
    if (ec) {
        std::error_code nettoyage;
        fs::remove(temporaire, nettoyage);
        throw std::runtime_error("Impossible de remplacer " + chemin.string() +
                                 " : " + ec.message());
    }
}

ResultatLecture lireCsv(const fs::path& chemin)
{
    std::ifstream flux{chemin, std::ios::binary};
    if (!flux) {
        throw std::runtime_error("Impossible d'ouvrir " + chemin.string());
    }

    ResultatLecture resultat;
    std::string ligne;
    std::size_t numero = 0;

    while (std::getline(flux, ligne)) {
        ++numero;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back(); // accepte les fins de ligne Windows
        }

        if (numero == 1) {
            if (ligne.starts_with(BOM)) ligne.erase(0, BOM.size());
            if (ligne != EN_TETE) {
                throw std::runtime_error("En-tête CSV inattendu");
            }
            continue;
        }

        if (ligne.empty()) continue;

        auto note = analyserNote(ligne);
        if (note) {
            resultat.notes.push_back(std::move(*note));
        } else {
            resultat.erreurs.push_back("ligne " + std::to_string(numero) +
                                       " : " + note.error());
        }
    }

    if (flux.bad()) {
        throw std::runtime_error("Erreur pendant la lecture de " + chemin.string());
    }
    return resultat;
}

int main()
{
    try {
        const fs::path chemin = fs::current_path() / "notes_inf201.csv";

        const std::vector<NoteCsv> notes{
            {"UIN-2026-001", "Aïssata Moussa", "INF201", 14.5},
            {"UIN-2026-002", "Issa \"le major\" Hama", "INF201", 17.0},
            {"UIN-2026-003", "Mariama Issoufou", "INF201", 9.75}
        };

        ecrireCsv(chemin, notes);
        std::cout << "Fichier créé : " << chemin << '\n';

        // Simulation de trois lignes saisies manuellement, volontairement invalides.
        {
            std::ofstream ajout{chemin, std::ios::app | std::ios::binary};
            if (!ajout) throw std::runtime_error("Impossible d'ajouter les lignes de test");
            ajout << "UIN-2026-004;Hawa Souley;INF201;abc\n"
                  << "UIN-2026-005;\"Abdou;INF201;12\n"
                  << "UIN-2026-006;Ibrahim Garba;INF201\n";
            ajout.close();
            if (!ajout) throw std::runtime_error("Échec de l'ajout des lignes de test");
        }

        const auto resultat = lireCsv(chemin);
        std::cout << "\n" << resultat.notes.size() << " note(s) valide(s) :\n";
        for (const auto& n : resultat.notes) {
            std::cout << "  " << n.matricule << " | " << n.nom << " | "
                      << n.codeUE << " | " << std::fixed << std::setprecision(2)
                      << n.note << '\n';
        }

        std::cout << "\n" << resultat.erreurs.size() << " erreur(s) :\n";
        for (const auto& erreur : resultat.erreurs) {
            std::cout << "  " << erreur << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
    return 0;
}
