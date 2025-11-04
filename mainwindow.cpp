#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QAbstractItemView>

// --- CONSTRUCTEUR ---
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentStaffIdForUpdate(0)
{
    ui->setupUi(this);

    // --- Initialisation du QTableWidget (tableWidget_4) ---
    if (ui->tableWidget_4) {
        // Augmenter le nombre de colonnes pour afficher tous les champs
        ui->tableWidget_4->setColumnCount(10);
        QStringList headers;
        headers << "IDST" << "Nom" << "Prénom" << "Email" << "Téléphone"
                << "Expérience" << "Rôle" << "Spécialité" << "Mot de passe" << "Disponibilité";
        ui->tableWidget_4->setHorizontalHeaderLabels(headers);
        ui->tableWidget_4->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget_4->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // Améliorations optionnelles
        ui->tableWidget_4->setAlternatingRowColors(true);
        ui->tableWidget_4->setSortingEnabled(true);

        // Définir des largeurs spécifiques
        ui->tableWidget_4->setColumnWidth(0, 50);   // IDST
        ui->tableWidget_4->setColumnWidth(1, 100);  // Nom
        ui->tableWidget_4->setColumnWidth(2, 100);  // Prénom
        ui->tableWidget_4->setColumnWidth(3, 150);  // Email
        ui->tableWidget_4->setColumnWidth(4, 100);  // Téléphone
    }

    loadStaffData();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// =======================================================================
// FONCTION UTILITAIRE : Chargement/Recherche du Staff
// =======================================================================

void MainWindow::loadStaffData(const QString &searchQuery)
{
    if (!ui->tableWidget_4) return;

    QSqlQuery query;
    QString sql = "SELECT IDST, NOM, PRENOM, MAIL, TEL, EXPERIENCE, ROLE, SPECIALITE, MDP, DISPO FROM STAFF";

    if (!searchQuery.isEmpty()) {
        sql += " WHERE NOM LIKE :searchQuery OR PRENOM LIKE :searchQuery OR MAIL LIKE :searchQuery";
    }

    query.prepare(sql);

    if (!searchQuery.isEmpty()) {
        query.bindValue(":searchQuery", "%" + searchQuery + "%");
    }

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur SQL", "Échec du chargement: " + query.lastError().text());
        return;
    }

    ui->tableWidget_4->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->tableWidget_4->insertRow(row);

        // Remplir toutes les colonnes
        ui->tableWidget_4->setItem(row, 0, new QTableWidgetItem(query.value(0).toString())); // IDST
        ui->tableWidget_4->setItem(row, 1, new QTableWidgetItem(query.value(1).toString())); // NOM
        ui->tableWidget_4->setItem(row, 2, new QTableWidgetItem(query.value(2).toString())); // PRENOM
        ui->tableWidget_4->setItem(row, 3, new QTableWidgetItem(query.value(3).toString())); // MAIL
        ui->tableWidget_4->setItem(row, 4, new QTableWidgetItem(query.value(4).toString())); // TEL
        ui->tableWidget_4->setItem(row, 5, new QTableWidgetItem(query.value(5).toString())); // EXPERIENCE
        ui->tableWidget_4->setItem(row, 6, new QTableWidgetItem(query.value(6).toString())); // ROLE
        ui->tableWidget_4->setItem(row, 7, new QTableWidgetItem(query.value(7).toString())); // SPECIALITE
        ui->tableWidget_4->setItem(row, 8, new QTableWidgetItem(query.value(8).toString())); // MDP
        ui->tableWidget_4->setItem(row, 9, new QTableWidgetItem(query.value(9).toString())); // DISPO

        row++;
    }

    // Ajuster automatiquement la largeur des colonnes
    ui->tableWidget_4->resizeColumnsToContents();
}

// =======================================================================
// CRUD STAFF TECHNIQUE
// =======================================================================

//  CRÉER (Affecter)
void MainWindow::on_pushButton_74_clicked()
{
    qDebug() << "=== DÉBUT AFFECTATION ===";

    if (currentStaffIdForUpdate != 0) {
        QMessageBox::warning(this, "Mode Modification", "Terminez la modification avant d'affecter.");
        return;
    }

    // Récupération et débogage des données
    QString idst = ui->lineEdit_53->text().trimmed();
    QString nom = ui->lineEdit_54->text().trimmed();
    QString prenom = ui->lineEdit_55->text().trimmed();
    QString mail = ui->lineEdit_56->text().trimmed();
    QString tel = ui->lineEdit_57->text().trimmed();
    QString experience = ui->lineEdit_58->text().trimmed();
    QString role = ui->comboBox_9->currentText();
    QString specialite = ui->lineEdit_59->text().trimmed();
    QString mdp = ui->lineEdit_60->text().trimmed();

    QString dispo = "NON";
    if (ui->radioButton_13->isChecked()) {
        dispo = "OUI";
    }

    // DÉBOGAGE : Afficher toutes les valeurs
    qDebug() << "IDST:" << idst;
    qDebug() << "NOM:" << nom;
    qDebug() << "PRENOM:" << prenom;
    qDebug() << "MAIL:" << mail;
    qDebug() << "TEL:" << tel;
    qDebug() << "EXPERIENCE:" << experience;
    qDebug() << "ROLE:" << role;
    qDebug() << "SPECIALITE:" << specialite;
    qDebug() << "MDP:" << mdp;
    qDebug() << "DISPO:" << dispo;

    // Validation
    if (idst.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Le champ IDST est obligatoire !");
        return;
    }

    if (nom.isEmpty() || prenom.isEmpty() || mail.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Nom, Prénom et Mail sont obligatoires !");
        return;
    }

    // Vérifier si l'IDST existe déjà
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM STAFF WHERE IDST = :idst");
    checkQuery.bindValue(":idst", idst.toInt());

    if (checkQuery.exec() && checkQuery.next()) {
        if (checkQuery.value(0).toInt() > 0) {
            QMessageBox::warning(this, "Erreur", "Cet IDST existe déjà !");
            return;
        }
    }

    // INSERTION avec IDP fixe
    QSqlQuery query;
    QString sql = "INSERT INTO STAFF (IDST, NOM, PRENOM, MAIL, TEL, EXPERIENCE, ROLE, SPECIALITE, MDP, DISPO, IDP) "
                  "VALUES (:idst, :nom, :prenom, :mail, :tel, :experience, :role, :specialite, :mdp, :dispo, :idp)";

    query.prepare(sql);
    query.bindValue(":idst", idst.toInt());
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":mail", mail);
    query.bindValue(":tel", tel);
    query.bindValue(":experience", experience);
    query.bindValue(":role", role);
    query.bindValue(":specialite", specialite);
    query.bindValue(":mdp", mdp);
    query.bindValue(":dispo", dispo);
    query.bindValue(":idp", 1); // IDP fixe à 1

    qDebug() << "Requête SQL:" << query.lastQuery();
    qDebug() << "Valeurs bindées:"
             << "IDST:" << idst.toInt()
             << "NOM:" << nom
             << "PRENOM:" << prenom
             << "IDP:" << 1;

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur SQL", "Échec de l'insertion: " + query.lastError().text());
        qDebug() << "Erreur détaillée:" << query.lastError().text();
    } else {
        QMessageBox::information(this, "Succès", "Membre ajouté avec succès !");
        qDebug() << "=== INSERTION RÉUSSIE ===";

        // Vider le formulaire
        ui->lineEdit_53->clear();
        ui->lineEdit_54->clear();
        ui->lineEdit_55->clear();
        ui->lineEdit_56->clear();
        ui->lineEdit_57->clear();
        ui->lineEdit_58->clear();
        ui->lineEdit_59->clear();
        ui->lineEdit_60->clear();
        ui->comboBox_9->setCurrentIndex(0);
        ui->radioButton_14->setChecked(true);

        loadStaffData();
    }
}

// 🔍 RECHERCHER : pushButton_71
void MainWindow::on_pushButton_71_clicked()
{
    QString searchText = ui->lineEdit_61->text().trimmed();
    qDebug() << "Recherche:" << searchText;

    if (!ui->tableWidget_4) return;

    QSqlQuery query;
    QString sql = "SELECT IDST, NOM, PRENOM, MAIL, TEL, EXPERIENCE, ROLE, SPECIALITE, MDP, DISPO FROM STAFF";

    if (!searchText.isEmpty()) {
        sql += " WHERE IDST LIKE :search";
    }

    query.prepare(sql);

    if (!searchText.isEmpty()) {
        query.bindValue(":search", "%" + searchText + "%");
    }

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur SQL", "Échec de la recherche: " + query.lastError().text());
        return;
    }

    ui->tableWidget_4->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->tableWidget_4->insertRow(row);
        ui->tableWidget_4->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        ui->tableWidget_4->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->tableWidget_4->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->tableWidget_4->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        ui->tableWidget_4->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        ui->tableWidget_4->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
        ui->tableWidget_4->setItem(row, 6, new QTableWidgetItem(query.value(6).toString()));
        ui->tableWidget_4->setItem(row, 7, new QTableWidgetItem(query.value(7).toString()));
        ui->tableWidget_4->setItem(row, 8, new QTableWidgetItem(query.value(8).toString()));
        ui->tableWidget_4->setItem(row, 9, new QTableWidgetItem(query.value(9).toString()));
        row++;
    }

    ui->tableWidget_4->resizeColumnsToContents();
}

// ➖ SUPPRIMER : pushButton_83
void MainWindow::on_pushButton_83_clicked()
{
    if (!ui->tableWidget_4 || ui->tableWidget_4->selectedItems().isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Sélectionnez une ligne à supprimer.");
        return;
    }

    int row = ui->tableWidget_4->selectedItems().first()->row();
    QString id_to_delete = ui->tableWidget_4->item(row, 0)->text();
    QString nom_to_delete = ui->tableWidget_4->item(row, 1)->text();

    if (QMessageBox::question(this, "Confirmation",
                              "Supprimer " + nom_to_delete + " (ID:" + id_to_delete + ") ?") == QMessageBox::No) {
        return;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM STAFF WHERE IDST = :idst");
    query.bindValue(":idst", id_to_delete.toInt());

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur", "Échec suppression: " + query.lastError().text());
    } else {
        QMessageBox::information(this, "Succès", "Supprimé avec succès.");
        loadStaffData();
    }
}

// 📝 MODIFIER Phase 1 : pushButton_73
void MainWindow::on_pushButton_73_clicked()
{
    if (!ui->tableWidget_4 || ui->tableWidget_4->selectedItems().isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Sélectionnez une ligne à modifier.");
        return;
    }

    int row = ui->tableWidget_4->selectedItems().first()->row();
    QString idst = ui->tableWidget_4->item(row, 0)->text();

    QSqlQuery query;
    query.prepare("SELECT * FROM STAFF WHERE IDST = :idst");
    query.bindValue(":idst", idst.toInt());

    if (!query.exec() || !query.next()) {
        QMessageBox::critical(this, "Erreur", "Données non trouvées.");
        return;
    }

    currentStaffIdForUpdate = idst.toInt();

    // Remplir le formulaire
    ui->lineEdit_53->setText(query.value("IDST").toString());
    ui->lineEdit_54->setText(query.value("NOM").toString());
    ui->lineEdit_55->setText(query.value("PRENOM").toString());
    ui->lineEdit_56->setText(query.value("MAIL").toString());
    ui->lineEdit_57->setText(query.value("TEL").toString());
    ui->lineEdit_58->setText(query.value("EXPERIENCE").toString());

    QString role = query.value("ROLE").toString();
    int index = ui->comboBox_9->findText(role);
    if (index != -1) ui->comboBox_9->setCurrentIndex(index);

    ui->lineEdit_59->setText(query.value("SPECIALITE").toString());
    ui->lineEdit_60->setText(query.value("MDP").toString());

    QString dispo = query.value("DISPO").toString();
    if (dispo == "OUI") {
        ui->radioButton_13->setChecked(true);
    } else {
        ui->radioButton_14->setChecked(true);
    }

    QMessageBox::information(this, "Modification", "Données chargées. Modifiez et cliquez sur MODIFIER.");
}

// 💾 MODIFIER Phase 2 : pushButton_75
void MainWindow::on_pushButton_75_clicked()
{
    if (currentStaffIdForUpdate == 0) {
        QMessageBox::warning(this, "Erreur", "Aucune modification en cours.");
        return;
    }

    // Récupérer les nouvelles valeurs
    QString nom = ui->lineEdit_54->text().trimmed();
    QString prenom = ui->lineEdit_55->text().trimmed();
    QString mail = ui->lineEdit_56->text().trimmed();
    QString tel = ui->lineEdit_57->text().trimmed();
    QString experience = ui->lineEdit_58->text().trimmed();
    QString role = ui->comboBox_9->currentText();
    QString specialite = ui->lineEdit_59->text().trimmed();
    QString mdp = ui->lineEdit_60->text().trimmed();

    QString dispo = "NON";
    if (ui->radioButton_13->isChecked()) dispo = "OUI";

    // Validation
    if (nom.isEmpty() || prenom.isEmpty() || mail.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Nom, Prénom et Mail obligatoires.");
        return;
    }

    QSqlQuery query;
    query.prepare("UPDATE STAFF SET NOM=:nom, PRENOM=:prenom, MAIL=:mail, TEL=:tel, "
                  "EXPERIENCE=:experience, ROLE=:role, SPECIALITE=:specialite, MDP=:mdp, DISPO=:dispo "
                  "WHERE IDST=:idst");

    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":mail", mail);
    query.bindValue(":tel", tel);
    query.bindValue(":experience", experience);
    query.bindValue(":role", role);
    query.bindValue(":specialite", specialite);
    query.bindValue(":mdp", mdp);
    query.bindValue(":dispo", dispo);
    query.bindValue(":idst", currentStaffIdForUpdate);

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur", "Échec mise à jour: " + query.lastError().text());
    } else {
        QMessageBox::information(this, "Succès", "Membre modifié avec succès.");

        // Réinitialiser
        currentStaffIdForUpdate = 0;
        ui->lineEdit_53->clear();
        ui->lineEdit_54->clear();
        ui->lineEdit_55->clear();
        ui->lineEdit_56->clear();
        ui->lineEdit_57->clear();
        ui->lineEdit_58->clear();
        ui->lineEdit_59->clear();
        ui->lineEdit_60->clear();
        ui->comboBox_9->setCurrentIndex(0);
        ui->radioButton_14->setChecked(true);

        loadStaffData();
    }
}

// =======================================================================
// SLOTS DE NAVIGATION (inchangés)
// =======================================================================
void MainWindow::on_pushButton_9_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_50_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_52_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_53_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_54_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_66_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_76_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_77_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_78_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_79_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_80_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_82_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_92_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_93_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_94_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_95_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_96_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_98_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_108_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_109_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_110_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_111_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_112_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_114_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_140_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_141_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_142_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_143_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_144_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_146_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_124_clicked() { ui->tabWidget->setCurrentIndex(1); }
void MainWindow::on_pushButton_125_clicked() { ui->tabWidget->setCurrentIndex(2); }
void MainWindow::on_pushButton_126_clicked() { ui->tabWidget->setCurrentIndex(3); }
void MainWindow::on_pushButton_127_clicked() { ui->tabWidget->setCurrentIndex(4); }
void MainWindow::on_pushButton_128_clicked() { ui->tabWidget->setCurrentIndex(5); }
void MainWindow::on_pushButton_130_clicked() { ui->tabWidget->setCurrentIndex(6); }
void MainWindow::on_pushButton_11_clicked() { }
void MainWindow::on_pushButton_8_clicked() { }
