#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Un enseignant peut être partagé avec d'autres entités de l'application.
class Enseignant {
public:
    explicit Enseignant(std::string nom);
    ~Enseignant();

    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }

private:
    std::string nom_;
};

class Departement;

/// Une filière appartient à son département, mais n'en possède pas le lien.
class Filiere {
public:
    Filiere(std::string nom, std::weak_ptr<const Departement> departement);

    void designerResponsable(std::weak_ptr<const Enseignant> responsable);
    [[nodiscard]] std::string description() const;

private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;
    std::weak_ptr<const Enseignant> responsable_;
};

/// Le département compose ses filières et détient des références partagées aux enseignants.
/// Il doit être créé par creer() afin que weak_from_this() soit correctement initialisé.
class Departement : public std::enable_shared_from_this<Departement> {
public:
    [[nodiscard]] static std::shared_ptr<Departement> creer(std::string nom);

    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }
    [[nodiscard]] std::size_t nombreEnseignants() const noexcept { return enseignants_.size(); }
    [[nodiscard]] std::size_t nombreFilieres() const noexcept { return filieres_.size(); }

    /// Le département garde une propriété partagée et renvoie une autre part à l'appelant.
    [[nodiscard]] std::shared_ptr<const Enseignant> recruter(std::string nom);

    /// Retire le propriétaire départemental ; l'objet vit tant qu'un autre shared_ptr le garde.
    void seSeparerDe(std::string_view nom);

    /// La filière est composée dans le département ; sa référence reste stable.
    Filiere& ouvrirFiliere(std::string nom);

    void afficher(std::ostream& sortie) const;

private:
    explicit Departement(std::string nom);

    std::string nom_;
    std::vector<std::shared_ptr<const Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;
};

} // namespace uin
