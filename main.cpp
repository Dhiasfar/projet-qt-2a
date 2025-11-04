#include "mainwindow.h"
#include "connection.h" // Inclure le fichier de connexion
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Tenter la connexion et afficher la boîte de message
    if (!createConnectionAndShowMsg()) {
        // Si la connexion échoue, retourner 1 pour indiquer une erreur et terminer l'application
        return 1;
    }

    // Si la connexion réussit, lancer l'application
    MainWindow w;
    w.show();

    return a.exec();
}
