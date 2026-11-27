/**
 * @file bdd.cpp
 * @brief Implémentation de la classe BaseDeDonnees.
 */
#include "bdd.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QVariant>
#include <qcoreapplication.h>
#include <qdebug.h>
#include <qsqldatabase.h>
#include <qsqlerror.h>

bool BaseDeDonnees::connecter(const QString& pilote, const QString& piloteOdbc,
    const QString& hote, int port, const QString& nomBase,
    const QString& utilisateur, const QString& motDePasse)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("DRIVER={MariaDB ODBC 3.2 Driver};SERVER=172.29.17.185;PORT=3306;DATABASE=station_meteo;UID=meteoQt12;PWD=meteoQt12;");

    qDebug() << "Tentative de connexion...";
    if (db.open())
        return true;
    else
        m_erreur = db.lastError().text();
        return false;
}

bool BaseDeDonnees::enregistrer(double tension, double temperature)
{
    QSqlQuery requete(m_db);

    // Requête préparée : les valeurs sont passées séparément (pas de concaténation)
    requete.prepare("INSERT INTO mesures (horodatage, tension, temperature) "
                    "VALUES (:horodatage, :tension, :temperature)");
    requete.bindValue(":horodatage", QDateTime::currentDateTime());
    requete.bindValue(":tension", tension);
    requete.bindValue(":temperature", temperature);

    if (!requete.exec()) {
        m_erreur = requete.lastError().text();
        return false;
    }
    return true;
}

QString BaseDeDonnees::derniereErreur() const
{
    return m_erreur;
}
