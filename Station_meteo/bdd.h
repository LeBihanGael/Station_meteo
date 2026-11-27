/**
 * @file bdd.h
 * @brief Classe d'accès à la base de données MySQL « station_meteo ».
 */
#pragma once

#include <QString>
#include <QSqlDatabase>

/**
 * @brief Connexion à la base MySQL et enregistrement des mesures.
 */
class BaseDeDonnees
{
public:
    /**
     * @brief Se connecte au serveur MySQL.
     * @param pilote Pilote Qt à utiliser : "QMYSQL" (pilote MySQL natif)
     *               ou "QODBC" (passe par le connecteur MySQL ODBC).
     * @param piloteOdbc Nom du pilote ODBC installé sous Windows
     *               (ex : "MySQL ODBC 9.4 Unicode Driver"), utilisé seulement avec QODBC.
     * @return true si la connexion a réussi.
     */
    bool connecter(const QString &pilote, const QString &piloteOdbc,
                   const QString &hote, int port, const QString &nomBase,
                   const QString &utilisateur, const QString &motDePasse);

    /**
     * @brief Enregistre une mesure avec la date et l'heure actuelles.
     * @param tension Tension lue en volts.
     * @param temperature Température calculée en °C.
     * @return true si l'enregistrement a réussi.
     */
    bool enregistrer(double tension, double temperature);

    /// @return Le message de la dernière erreur.
    QString derniereErreur() const;

private:
    QSqlDatabase m_db;  ///< Connexion à la base
    QString m_erreur;   ///< Dernière erreur rencontrée
};

