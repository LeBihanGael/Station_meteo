//*********************************************************************************************
//* Programme : bdd.h                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Créer la classe pour la base de donnée
//* Programmes associés : AUCUN
//*********************************************************************************************
#pragma once

#include <QSqlDatabase>
#include <QString>

class BaseDeDonnees
{
public:
    bool connecter();
    bool enregistrer(double tension, double temperature);
    QString erreur();

private:
    QSqlDatabase db;
};

