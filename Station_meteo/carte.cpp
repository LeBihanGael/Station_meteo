/**
 * @file carte.cpp
 * @brief Implémentation de la classe CarteK8055.
 */
#include "carte.h"

CarteK8055::CarteK8055(int adresse)
    : m_openDevice(nullptr), m_closeDevice(nullptr), m_readAnalogChannel(nullptr),
      m_adresse(adresse), m_ouverte(false)
{
}

CarteK8055::~CarteK8055()
{
    fermer();
}

bool CarteK8055::ouvrir()
{
    // 1. Chargement de la DLL (une seule fois)
    if (!m_dll.isLoaded()) {
        m_dll.setFileName("K8055D");
        if (!m_dll.load()) {
            m_erreur = "Impossible de charger K8055D.dll : " + m_dll.errorString();
            return false;
        }

        // On récupère l'adresse des fonctions dont on a besoin
        m_openDevice = reinterpret_cast<FctOpenDevice>(m_dll.resolve("OpenDevice"));
        m_closeDevice = reinterpret_cast<FctCloseDevice>(m_dll.resolve("CloseDevice"));
        m_readAnalogChannel = reinterpret_cast<FctReadAnalogChannel>(m_dll.resolve("ReadAnalogChannel"));

        if (!m_openDevice || !m_closeDevice || !m_readAnalogChannel) {
            m_erreur = "Fonctions introuvables dans K8055D.dll";
            m_dll.unload();
            return false;
        }
    }

    // 2. Ouverture de la carte : OpenDevice renvoie l'adresse, ou -1 si la carte n'est pas trouvée
    if (m_openDevice(m_adresse) == -1) {
        m_erreur = QString("Carte K8055 introuvable à l'adresse %1").arg(m_adresse);
        return false;
    }

    m_ouverte = true;
    return true;
}

void CarteK8055::fermer()
{
    if (m_ouverte) {
        m_closeDevice();
        m_ouverte = false;
    }
}

bool CarteK8055::estOuverte() const
{
    return m_ouverte;
}

int CarteK8055::lireValeur(int canal) const
{
    if (!m_ouverte) {
        return 0;
    }
    return static_cast<int>(m_readAnalogChannel(canal));
}

double CarteK8055::lireTension(int canal) const
{
    // Convertisseur 8 bits : 0 -> 0 V et 255 -> 5 V
    // donc U = N * 5 / 255 (un pas vaut environ 19,6 mV)
    return lireValeur(canal) * TENSION_MAX / VALEUR_MAX;
}

QString CarteK8055::derniereErreur() const
{
    return m_erreur;
}
