-- Base de données de la station météo
-- À importer dans phpMyAdmin (onglet "Importer") ou à coller dans l'onglet "SQL".

CREATE DATABASE IF NOT EXISTS station_meteo CHARACTER SET utf8mb4;
USE station_meteo;

CREATE TABLE IF NOT EXISTS mesures (
    id          INT UNSIGNED NOT NULL AUTO_INCREMENT,  -- numéro de la mesure
    horodatage  DATETIME     NOT NULL,                 -- date et heure de la mesure
    tension     DECIMAL(5,3) NOT NULL,                 -- tension lue, en V (ex : 2.745)
    temperature DECIMAL(5,2) NOT NULL,                 -- température, en °C (ex : 21.83)
    PRIMARY KEY (id)
);
