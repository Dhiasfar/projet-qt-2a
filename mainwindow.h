#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString> // Nécessaire pour QString

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    // Variable pour stocker l'ID de l'employé en cours de modification
    int currentStaffIdForUpdate;

    // Fonction utilitaire pour charger ou filtrer les données du staff
    void loadStaffData(const QString &searchQuery = QString());

private slots:
    // Slots CRUD Staff Technique
    void on_pushButton_74_clicked(); // CRÉER (Affecter)
    void on_pushButton_71_clicked(); // LIRE (Rechercher)
    void on_pushButton_83_clicked(); // SUPPRIMER
    void on_pushButton_73_clicked(); // MODIFIER Phase 1 (Charger)
    void on_pushButton_75_clicked(); // MODIFIER Phase 2 (Enregistrer)

    // ... (Gardez tous vos autres slots de navigation ici, ils n'ont pas changé) ...
    void on_pushButton_11_clicked();
    void on_pushButton_8_clicked();
    void on_pushButton_9_clicked();
    void on_pushButton_50_clicked();
    void on_pushButton_52_clicked();
    void on_pushButton_53_clicked();
    void on_pushButton_54_clicked();
    void on_pushButton_66_clicked();
    void on_pushButton_76_clicked();
    void on_pushButton_77_clicked();
    void on_pushButton_78_clicked();
    void on_pushButton_79_clicked();
    void on_pushButton_80_clicked();
    void on_pushButton_82_clicked();
    void on_pushButton_98_clicked();
    void on_pushButton_92_clicked();
    void on_pushButton_93_clicked();
    void on_pushButton_94_clicked();
    void on_pushButton_95_clicked();
    void on_pushButton_96_clicked();
    void on_pushButton_108_clicked();
    void on_pushButton_109_clicked();
    void on_pushButton_110_clicked();
    void on_pushButton_111_clicked();
    void on_pushButton_112_clicked();
    void on_pushButton_114_clicked();
    void on_pushButton_140_clicked();
    void on_pushButton_141_clicked();
    void on_pushButton_142_clicked();
    void on_pushButton_143_clicked();
    void on_pushButton_144_clicked();
    void on_pushButton_146_clicked();
    void on_pushButton_124_clicked();
    void on_pushButton_125_clicked();
    void on_pushButton_126_clicked();
    void on_pushButton_127_clicked();
    void on_pushButton_128_clicked();
    void on_pushButton_130_clicked();
};

#endif // MAINWINDOW_H
