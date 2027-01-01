#pragma once

#include <optional>
#include <string>

namespace heritage_multiple {

class Personne {
public:
    explicit Personne(std::string nom);
    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }

private:
    std::string nom_;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule);
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }

private:
    std::string matricule_;
};

class Employe : public Personne {
public:
    Employe(std::string nom, long long indemnite);
    [[nodiscard]] long long indemnite() const noexcept { return indemnite_; }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(std::string nom, std::string matricule, long long indemnite,
             std::string ueEncadree);

private:
    std::string ueEncadree_;
};

} // namespace heritage_multiple

namespace heritage_virtuel {

class Personne {
public:
    explicit Personne(std::string nom);
    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }

private:
    std::string nom_;
};

class Etudiant : public virtual Personne {
public:
    Etudiant(std::string nom, std::string matricule);
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }

private:
    std::string matricule_;
};

class Employe : public virtual Personne {
public:
    Employe(std::string nom, long long indemnite);
    [[nodiscard]] long long indemnite() const noexcept { return indemnite_; }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(std::string nom, std::string matricule, long long indemnite,
             std::string ueEncadree);

private:
    std::string ueEncadree_;
};

} // namespace heritage_virtuel

namespace composition {

class Personne {
public:
    explicit Personne(std::string nom);
    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }

private:
    std::string nom_;
};

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule);

    void signerContrat(ContratMonitorat contrat);
    void terminerContrat() noexcept;
    [[nodiscard]] bool estMoniteur() const noexcept { return monitorat_.has_value(); }
    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const noexcept
    {
        return monitorat_;
    }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

} // namespace composition
