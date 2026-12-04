//*********************************************************************************************
//* Programme : Station_meteo.cpp                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Fonctions pour calculer la température, pour afficher les valeurs de tensions et de températures.
//* Programmes associés : Station_meteo.h
//*********************************************************************************************
#include "Station_meteo.h"

// reglages de la carte
const int ADRESSE_CARTE = 0;   // cavaliers SK5 / SK6
const int CANAL = 1;           // entree analogique de la sonde

// une mesure toutes les 5 s pendant 5 min -> 60 mesures
const int PERIODE = 5000;
const int NB_MESURES = 60;

// etalonnage de la sonde : T = a * U + b
const double A = 16.32;
const double B = -22.94;


Station_meteo::Station_meteo(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    nbMesures = 0;

    connect(&timer, &QTimer::timeout, this, &Station_meteo::acquerir);

    if (!bdd.connecter())
        ui.labelEtat->setText("Erreur BDD : " + bdd.erreur());
}

//---------------------------------------------------------------------------------------------
//* Fonction permettent de démarrer la saisie des valeurs
//* Paramètres :
//*
//* Valeur de retour : pas de valeur de retour, ca appelle la fonction acquérir.
//---------------------------------------------------------------------------------------------
void Station_meteo::on_boutonDemarrer_clicked()
{
    if (!carte.ouvrir(ADRESSE_CARTE)) {
        ui.labelEtat->setText("Erreur : carte K8055 ou DLL introuvable");
        return;
    }

    nbMesures = 0;
    ui.boutonDemarrer->setEnabled(false);
    timer.start(PERIODE);
    acquerir();  // premiere mesure sans attendre les 5 s
}


//---------------------------------------------------------------------------------------------
//* Fonction permettent de d'acquérir les valeurs de la carte.
//* Paramètres :
//*
//* Valeur de retour : Tension, température et le nombre de mesures afficher sur l'ui
//---------------------------------------------------------------------------------------------
void Station_meteo::acquerir()
{
    double tension = carte.lireTension(CANAL);
    double temperature = A * tension + B;

    ui.labelTension->setText("Tension : " + QString::number(tension, 'f', 3) + " V");
    ui.labelTemperature->setText("Température : " + QString::number(temperature, 'f', 1) + " °C");

    nbMesures++;
    QString etat = "Mesure " + QString::number(nbMesures) + " / " + QString::number(NB_MESURES);

    if (!bdd.enregistrer(tension, temperature))
        etat += " (non enregistrée)";

    // au bout de 5 min on arrete
    if (nbMesures >= NB_MESURES) {
        timer.stop();
        ui.boutonDemarrer->setEnabled(true);
        etat += " - Terminé";
    }

    ui.labelEtat->setText(etat);
}