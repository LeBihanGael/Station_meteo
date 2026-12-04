//*********************************************************************************************
//* Programme : carte.cpp                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 27/11/2026
//*
//* Programmeurs : Antoine Deschamps                                               Classe : CIEL2
//*                Gaël Le Bihan
//*--------------------------------------------------------------------------------------------
//* But : Fonctions pour ouvrir, fermer, lire les valeurs renvoyés par la carte
//* Programmes associés : carte.h
//*********************************************************************************************
#include "carte.h"
#include <QLibrary>

CarteK8055::CarteK8055()
{
    OpenDevice = nullptr;
    CloseDevice = nullptr;
    ReadAnalogChannel = nullptr;
    ouverte = false;
}

//---------------------------------------------------------------------------------------------
//* Fonction pour fermer l'acces a la carte
//* Paramètres :
//*
//* Valeur de retour : 
//---------------------------------------------------------------------------------------------
CarteK8055::~CarteK8055()
{
    fermer();
}

//---------------------------------------------------------------------------------------------
//* Fonction permettent d'ouvrir l'acces à la carte pour se connecter
//* Paramètres :
//*  - int adresse : l'adresse de la carte, port USB.
//*
//* Valeur de retour : true si la carte est trouvée, false si elle est pas trouvée ou si il manque la DLL
//---------------------------------------------------------------------------------------------
bool CarteK8055::ouvrir(int adresse)
{
    if (ouverte)
        return true;

    // on recupere les fonctions dans la DLL
    OpenDevice = (T_OpenDevice)QLibrary::resolve("K8055D", "OpenDevice");
    CloseDevice = (T_CloseDevice)QLibrary::resolve("K8055D", "CloseDevice");
    ReadAnalogChannel = (T_ReadAnalogChannel)QLibrary::resolve("K8055D", "ReadAnalogChannel");

    if (OpenDevice == nullptr || CloseDevice == nullptr || ReadAnalogChannel == nullptr)
        return false;  // DLL pas trouvee

    // OpenDevice renvoie -1 si la carte n'est pas branchee
    if (OpenDevice(adresse) == -1)
        return false;

    ouverte = true;
    return true;
}

//---------------------------------------------------------------------------------------------
//* Fonction permettant de fermer l'acess a la carte
//* Paramètres :
//*
//* Valeur de retour : 
//---------------------------------------------------------------------------------------------
void CarteK8055::fermer()
{
    if (ouverte) {
        CloseDevice();
        ouverte = false;
    }
}

//---------------------------------------------------------------------------------------------
//* Fonction permettant de lire la tension renvoyer par la carte
//* Paramètres :
//*  - int canal : canal de la carte ou transite les données, comme la valeurs numériques
//*
//* Valeur de retour : int valeur, valeur de la tension obtenu de la valeur numérique.
//---------------------------------------------------------------------------------------------
double CarteK8055::lireTension(int canal)
{
    if (!ouverte)
        return 0;

    // CAN 8 bits : 0 -> 0 V et 255 -> 5 V
    int valeur = ReadAnalogChannel(canal);
    return valeur * 5.0 / 255;
}
