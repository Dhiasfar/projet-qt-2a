#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox> // Ajout pour la boîte de message

class Connection
{
public:
    Connection();
    // La fonction qui tente la connexion et retourne le statut
    bool createconnect();
};

// Fonction utilitaire qui appelle createconnect et affiche une QMessageBox
bool createConnectionAndShowMsg();

#endif // CONNECTION_H
