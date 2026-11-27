/**
 * @file carte.h
 * @brief Classe de pilotage de la carte USB Velleman K8055.
 */
#pragma once

#include <QLibrary>
#include <QString>

/**
 * @brief Représente une carte K8055.
 *
 * L'adresse de la carte est donnée par l'application (elle n'est pas fixée dans la classe).
 * Elle se règle sur la carte avec les cavaliers SK5 et SK6.
 *
 * La DLL Velleman K8055D.dll est chargée au moment de l'ouverture (avec QLibrary) :
 * pas besoin de K8055D.lib, il suffit que K8055D.dll soit à côté de l'exécutable
 * ou dans le dossier du projet. ATTENTION : la DLL est en 32 bits, le programme
 * doit donc être compilé en 32 bits pour pouvoir l'utiliser.
 */
class CarteK8055
{
public:
    /// Valeur maximale renvoyée par le convertisseur 8 bits (2^8 - 1).
    static const int VALEUR_MAX = 255;

    /// Tension maximale de l'entrée analogique, en volts.
    static constexpr double TENSION_MAX = 5.0;

    /**
     * @brief Constructeur.
     * @param adresse Adresse de la carte (0 à 3).
     */
    explicit CarteK8055(int adresse);

    /// Destructeur : ferme la carte si elle est ouverte.
    ~CarteK8055();

    /**
     * @brief Charge la DLL et ouvre la communication avec la carte.
     * @return true si la carte a été trouvée.
     */
    bool ouvrir();

    /// Ferme la communication avec la carte.
    void fermer();

    /// @return true si la carte est ouverte.
    bool estOuverte() const;

    /**
     * @brief Lit la valeur numérique brute d'une entrée analogique.
     * @param canal Numéro de l'entrée (1 ou 2).
     * @return Valeur entre 0 et 255.
     */
    int lireValeur(int canal) const;

    /**
     * @brief Lit la tension présente sur une entrée analogique.
     * @param canal Numéro de l'entrée (1 ou 2).
     * @return Tension en volts (0 à 5 V).
     */
    double lireTension(int canal) const;

    /// @return Le message de la dernière erreur.
    QString derniereErreur() const;

private:
    // Types des fonctions de la DLL (convention d'appel __stdcall)
    typedef long (__stdcall *FctOpenDevice)(long adresse);
    typedef void (__stdcall *FctCloseDevice)();
    typedef long (__stdcall *FctReadAnalogChannel)(long canal);

    QLibrary m_dll;                             ///< DLL K8055D
    FctOpenDevice m_openDevice;                 ///< Fonction OpenDevice de la DLL
    FctCloseDevice m_closeDevice;               ///< Fonction CloseDevice de la DLL
    FctReadAnalogChannel m_readAnalogChannel;   ///< Fonction ReadAnalogChannel de la DLL

    int m_adresse;    ///< Adresse de la carte
    bool m_ouverte;   ///< true si la carte est ouverte
    QString m_erreur; ///< Dernière erreur rencontrée
};
