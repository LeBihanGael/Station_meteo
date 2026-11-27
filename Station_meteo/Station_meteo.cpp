/**
 * @file Station_meteo.cpp
 * @brief Implémentation de la fenêtre principale.
 */
#include "Station_meteo.h"

#include <QSettings>
#include <QCoreApplication>
#include <QFile>

Station_meteo::Station_meteo(QWidget *parent)
    : QMainWindow(parent), m_bddConnectee(false), m_nbMesures(0)
{
    ui.setupUi(this);

    // --- Lecture du fichier de configuration (non versionné : contient le mot de passe)
    // On le cherche à côté de l'exécutable, sinon dans le dossier de travail
    // (sous Visual Studio, c'est le dossier du projet).
    QString chemin = QCoreApplication::applicationDirPath() + "/config.ini";
    if (!QFile::exists(chemin)) {
        chemin = "config.ini";
    }
    QSettings config(chemin, QSettings::IniFormat);

    int adresse = config.value("carte/adresse", 1).toInt();
    m_canal = config.value("carte/canal", 1).toInt();
    m_a = config.value("conversion/a", 16.32).toDouble();
    m_b = config.value("conversion/b", -22.94).toDouble();

    // L'adresse vient de l'application, pas de la classe
    m_carte = new CarteK8055(adresse);

    // Toutes les 5 s, le timer appelle acquerir()
    connect(&m_timer, &QTimer::timeout, this, &Station_meteo::acquerir);

    // --- Connexion à la base
    m_bddConnectee = m_bdd.connecter(
        config.value("bdd/pilote", "QODBC").toString(),
        config.value("bdd/pilote_odbc", "MySQL ODBC 9.4 Unicode Driver").toString(),
        config.value("bdd/hote", "localhost").toString(),
        config.value("bdd/port", 3306).toInt(),
        config.value("bdd/nom", "station_meteo").toString(),
        config.value("bdd/utilisateur", "root").toString(),
        config.value("bdd/motdepasse", "").toString());

    if (!m_bddConnectee) {
        ui.labelEtat->setText("Erreur BDD : " + m_bdd.derniereErreur());
    }
}

Station_meteo::~Station_meteo()
{
    delete m_carte;  // le destructeur de la carte la ferme
}

void Station_meteo::on_boutonDemarrer_clicked()
{
    if (!m_carte->estOuverte() && !m_carte->ouvrir()) {
        ui.labelEtat->setText("Erreur : " + m_carte->derniereErreur());
        return;
    }

    m_nbMesures = 0;
    ui.boutonDemarrer->setEnabled(false);
    m_timer.start(PERIODE_MS);
    acquerir();  // première mesure tout de suite
}

void Station_meteo::acquerir()
{
    // 1. Lecture de la tension
    double tension = m_carte->lireTension(m_canal);

    // 2. Conversion en température (coefficients issus de l'étalonnage)
    double temperature = m_a * tension + m_b;

    // 3. Affichage
    ui.labelTension->setText(QString("Tension : %1 V").arg(tension, 0, 'f', 3));
    ui.labelTemperature->setText(QString("Température : %1 °C").arg(temperature, 0, 'f', 1));

    // 4. Enregistrement
    m_nbMesures++;
    QString etat = QString("Mesure %1 / %2").arg(m_nbMesures).arg(NB_MESURES_MAX);

    if (!m_bddConnectee) {
        etat += " (non enregistrée : pas de BDD)";
    } else if (!m_bdd.enregistrer(tension, temperature)) {
        etat += " - Erreur BDD : " + m_bdd.derniereErreur();
    }
    ui.labelEtat->setText(etat);

    // 5. Arrêt automatique au bout de 5 minutes (60 mesures)
    if (m_nbMesures >= NB_MESURES_MAX) {
        m_timer.stop();
        ui.labelEtat->setText(etat + " - Terminé");
        ui.boutonDemarrer->setEnabled(true);
    }
}
