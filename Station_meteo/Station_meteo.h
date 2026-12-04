/**
//*********************************************************************************************
//* Programme : Station_meteo.h                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Créer la classe pour calculer la température avec les valeurs de la carte
//* Programmes associés : carte.h, bdd.h, ui_Station_meteo.h
//*********************************************************************************************
/**/
#pragma once

#include <QtWidgets/QMainWindow>
#include <QTimer>

#include "ui_Station_meteo.h"
#include "carte.h"
#include "bdd.h"

class Station_meteo : public QMainWindow
{
    Q_OBJECT

public:
    Station_meteo(QWidget* parent = nullptr);

private slots:
    void on_boutonDemarrer_clicked();
    void acquerir();

private:
    Ui::Station_meteoClass ui;

    CarteK8055 carte;
    BaseDeDonnees bdd;
    QTimer timer;
    int nbMesures;
};
