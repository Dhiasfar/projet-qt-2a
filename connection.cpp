#include "connection.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox> // Inclus ici aussi pour l'implémentation

Connection::Connection()
{
    // Le constructeur ne fait rien pour l'instant
}

bool Connection::createconnect()
{
    bool test=false;
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Source_Projet2A");//inserer le nom de la source de données
    db.setUserName("dhia");//inserer nom de l'utilisateur
    db.setPassword("11458907");//inserer mot de passe de cet utilisateur

    if (db.open())
        test=true;

    // Retourne le statut de la connexion
    return  test;
}

// Fonction utilitaire pour la connexion et l'affichage des messages
bool createConnectionAndShowMsg()
{
    Connection c;
    bool connected = c.createconnect();

    if (connected) {
        // Succès: afficher une boîte de message d'information
        QMessageBox::information(nullptr,
                                 "Connexion OK",
                                 "Connexion à la base de données établie avec succès.");
    } else {
        // Échec: afficher une boîte de message d'erreur avec les détails
        QMessageBox::critical(nullptr,
                              "Erreur de Connexion",
                              "La connexion à la base de données a échoué.\nVeuillez vérifier la source de données ODBC.\n\n"
                                  + QSqlDatabase::database().lastError().text());
    }

    return connected;
}
