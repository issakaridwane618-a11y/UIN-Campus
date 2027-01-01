#pragma once

#include <string>
#include <string_view>

/// Base abstraite de tous les canaux de notification.
/// envoyer() fixe l'ordre des contrôles et du comptage (idiome NVI).
class Notificateur {
public:
    virtual ~Notificateur() = default;

    /// Valide le message et le destinataire, transmet, puis compte l'envoi.
    /// @throws std::invalid_argument si le message est vide ou le destinataire invalide.
    void envoyer(std::string_view destinataire, std::string_view message);

    [[nodiscard]] int nombreEnvois() const noexcept { return nombreEnvois_; }
    [[nodiscard]] virtual std::string_view canal() const noexcept = 0;

protected:
    Notificateur() = default;

private:
    // Seule envoyer() décide quand ces opérations spécialisées sont appelées.
    [[nodiscard]] virtual bool destinataireValide(std::string_view destinataire) const = 0;
    virtual void transmettre(std::string_view destinataire, std::string_view message) = 0;

    int nombreEnvois_{0};
};

/// Capacité facultative : un canal peut ou non fournir un accusé de réception.
class AvecAccuseReception {
public:
    virtual ~AvecAccuseReception() = default;
    [[nodiscard]] virtual bool accuseRecu(std::string_view destinataire) const = 0;

protected:
    AvecAccuseReception() = default;
};

/// Notifications SMS nigériennes (+227 suivi de huit chiffres).
class NotificateurSMS final : public Notificateur {
public:
    [[nodiscard]] std::string_view canal() const noexcept override { return "SMS"; }

private:
    [[nodiscard]] bool destinataireValide(std::string_view numero) const override;
    void transmettre(std::string_view numero, std::string_view message) override;
};

/// Notifications par courriel ; cette classe seule implémente la capacité d'accusé.
class NotificateurCourriel final : public Notificateur, public AvecAccuseReception {
public:
    [[nodiscard]] std::string_view canal() const noexcept override { return "Courriel"; }
    [[nodiscard]] bool accuseRecu(std::string_view adresse) const override;

private:
    [[nodiscard]] bool destinataireValide(std::string_view adresse) const override;
    void transmettre(std::string_view adresse, std::string_view message) override;

    std::string dernierDestinataire_;
};
