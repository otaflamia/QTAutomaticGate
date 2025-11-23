#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "serialcomm.h"
#include "logmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_connectButton_clicked();
    void on_activateButton_clicked();
    void on_deactivateButton_clicked();
    void handleNewData(const QString &data);
    void on_clearLogsButton_clicked();
    void on_saveLogsButton_clicked();
    void on_aboutButton_clicked();

private:
    Ui::MainWindow *ui;
    SerialComm serialComm;
    LogManager logManager;

    bool gateActive = false;
    bool objectPreviouslyDetected = false;
};

#endif
