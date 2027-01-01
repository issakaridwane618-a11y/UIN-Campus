#pragma once

#include <string>

class Examen {
public:
    struct Creneau {
        int jour;          // 1 = lundi, …, 6 = samedi
        int debutMinutes;  // minutes depuis minuit
        int dureeMinutes;

        [[nodiscard]] constexpr int fin() const noexcept
        {
            return debutMinutes + dureeMinutes;
        }
    };

    /// Crée un examen après validation de l'UE, de la salle et du créneau.
    /// @throws std::invalid_argument si une donnée ne respecte pas les règles.
    [[nodiscard]] static Examen planifier(std::string codeUE, std::string salle,
                                          Creneau creneau);

    /// Nombre d'examens créés avec succès depuis le démarrage du programme.
    [[nodiscard]] static int nombrePlanifies() noexcept;

    [[nodiscard]] const std::string& codeUE() const noexcept { return codeUE_; }
    [[nodiscard]] const std::string& salle() const noexcept { return salle_; }
    [[nodiscard]] const Creneau& creneau() const noexcept { return creneau_; }

    // Ami caché : trouvé par ADL lors d'un appel seChevauchent(a, b).
    friend bool seChevauchent(const Examen& a, const Examen& b) noexcept
    {
        return a.salle_ == b.salle_
            && a.creneau_.jour == b.creneau_.jour
            && a.creneau_.debutMinutes < b.creneau_.fin()
            && b.creneau_.debutMinutes < a.creneau_.fin();
    }

private:
    Examen(std::string codeUE, std::string salle, Creneau creneau);

    inline static int nombrePlanifies_{};

    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;
};
