//*********************************************************************************************
//* Programme : bdd.cpp                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Fonctions pour se connecter a la BDD, et pour pouvoir enregistrer les valeurs dans la BDD
//* Programmes associés : bdd.h
//*********************************************************************************************
#include "bdd.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QVariant>
#include <qcoreapplication.h>
#include <qdebug.h>
#include <qsqldatabase.h>
#include <qsqlerror.h>


//---------------------------------------------------------------------------------------------
//* Fonction permettant de se connecter a la BDD.
//* Paramètres :
//*
//* Valeur de retour : Base de données connecter.
//---------------------------------------------------------------------------------------------
bool BaseDeDonnees::connecter()
{
    // connexion a la base MariaDB par ODBC
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("DRIVER={MariaDB ODBC 3.2 Driver};SERVER=172.29.17.185;PORT=3306;"
        "DATABASE=station_meteo;UID=meteoQt12;PWD=meteoQt12;");
    return db.open();
}

//---------------------------------------------------------------------------------------------
//* Fonction permettant d'inserer les valeurs de la carte dans la BDD
//* Paramètres :
//*  - double tension : valeur de la tension reçu par la carte.
//   - double temperature : valeur de la temperature par la carte.
//*
//* Valeur de retour : La requete s'exécute pour inserer les valeurs dans la BDD.
//---------------------------------------------------------------------------------------------
bool BaseDeDonnees::enregistrer(double tension, double temperature)
{
    if (!db.isOpen())
        return false;

    QSqlQuery requete(db);
    requete.prepare("INSERT INTO mesures (horodatage, tension, temperature) VALUES (NOW(), ?, ?)");
    requete.addBindValue(tension);
    requete.addBindValue(temperature);
    return requete.exec();
}

QString BaseDeDonnees::erreur()
{
    return db.lastError().text();
}