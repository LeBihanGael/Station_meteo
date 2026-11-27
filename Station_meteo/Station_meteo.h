/**
 * @file Station_meteo.h
 * @brief Fenêtre principale : acquisition, affichage et enregistrement.
 */
#pragma once

#include <QtWidgets/QMainWindow>
#include <QTimer>

#include "ui_Station_meteo.h"
#include "carte.h"
#include "bdd.h"

/**
 * @brief Fenêtre de la station météo.
 *
 * Toutes les 5 secondes : lecture de la tension, calcul de la température,
 * affichage et enregistrement dans la base. Arrêt automatique au bout de 5 minutes.
 */
class Station_meteo : public QMainWindow
{
    Q_OBJECT

public:
    Station_meteo(QWidget *parent = nullptr);
    ~Station_meteo();

private slots:
    /// Clic sur le bouton « Démarrer » : lance une acquisition de 5 minutes.
    /// (connecté automatiquement grâce à son nom on_<objet>_<signal>)
    void on_boutonDemarrer_clicked();

    /// Fait une mesure (appelée par le timer toutes les 5 s).
    void acquerir();

private:
    static const int PERIODE_MS = 5000;                          ///< 5 secondes
    static const int DUREE_MAX_MS = 5 * 60 * 1000;               ///< 5 minutes
    static const int NB_MESURES_MAX = DUREE_MAX_MS / PERIODE_MS; ///< 60 mesures

    Ui::Station_meteoClass ui;  ///< Interface dessinée dans Station_meteo.ui

    CarteK8055 *m_carte;   ///< Carte K8055
    BaseDeDonnees m_bdd;   ///< Base de données
    bool m_bddConnectee;   ///< true si la base est connectée
    QTimer m_timer;        ///< Timer d'acquisition

    int m_canal;           ///< Entrée analogique de la sonde (1 ou 2)
    double m_a;            ///< Coefficient a de T = a * U + b (°C/V)
    double m_b;            ///< Coefficient b de T = a * U + b (°C)
    int m_nbMesures;       ///< Nombre de mesures faites
};
