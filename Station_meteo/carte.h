//*********************************************************************************************
//* Programme : carte.h                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Créer la classe pour la carte, ouvrir, fermer, lire la valeur.
//* Programmes associés : AUCUN
//*********************************************************************************************
#pragma once


class CarteK8055
{
public:
    CarteK8055();
    ~CarteK8055();

    bool ouvrir(int adresse);
    void fermer();
    double lireTension(int canal);

private:
    // types des fonctions de la DLL
    typedef long(__stdcall* T_OpenDevice)(long);
    typedef void(__stdcall* T_CloseDevice)();
    typedef long(__stdcall* T_ReadAnalogChannel)(long);

    T_OpenDevice OpenDevice;
    T_CloseDevice CloseDevice;
    T_ReadAnalogChannel ReadAnalogChannel;

    bool ouverte;
};