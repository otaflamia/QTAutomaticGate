#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QDateTime>
#include <QMessageBox>
#include <QTextStream>
#include <QRegularExpression>
#include <QDir>
#include "aboutdialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->statusLabel->setText("Gate inactive");

    gateActive = false;

    connect(&serialComm, &SerialComm::newData, this, &MainWindow::handleNewData);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_connectButton_clicked()
{
    if (serialComm.isConnected()) {

        QString msg = QString("[%1] Connection ignored: already connected.")
                          .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

        QMessageBox::information(this,
                                 "Already connected",
                                 "The Arduino is already connected.");

        ui->textLogs->append(msg);

        logManager.saveLog(msg);

        return;
    }

    if (serialComm.autoConnect()) {

        ui->statusLabel->setText("Connected to Arduino");

        QString msg = QString("[%1] Successfully connected to Arduino.")
                          .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

        ui->textLogs->append(msg);
        logManager.saveLog(msg);

    } else {

        QMessageBox::warning(this, "Connection Error", "No Arduino found.");

        QString msg = QString("[%1] Connection failed: no Arduino found.")
                          .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

        ui->textLogs->append(msg);
        logManager.saveLog(msg);
    }
}


void MainWindow::on_activateButton_clicked()
{
    if (!serialComm.isConnected()) {
        QMessageBox::warning(this, "Error", "Connect to Arduino first.");
        return;
    }

    if (gateActive) {
        QMessageBox::information(this, "Info", "Gate is already active.");
        return;
    }

    gateActive = true;
    objectPreviouslyDetected = false;

    serialComm.sendData("ACTIVATE");

    ui->statusLabel->setText("Gate activated");

    QString msg = QString("[%1] Gate activated.")
                      .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

    ui->textLogs->append(msg);
    logManager.saveLog(msg);
}

void MainWindow::on_deactivateButton_clicked()
{
    if (!serialComm.isConnected()) {
        QMessageBox::warning(this, "Error", "Connect to Arduino first.");
        return;
    }

    if (!gateActive) {
        QMessageBox::information(this, "Info", "Gate is already inactive.");
        return;
    }

    gateActive = false;
    objectPreviouslyDetected = false;

    serialComm.sendData("OPEN_MANUAL");

    ui->statusLabel->setText("Gate deactivated (opened)");

    QString msg = QString("[%1] Gate deactivated. Gate forced open.")
                      .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

    ui->textLogs->append(msg);
    logManager.saveLog(msg);
}

void MainWindow::handleNewData(const QString &data)
{
    if (data.contains("CYCLE_RESET")) {
        objectPreviouslyDetected = false;
        return;
    }

    if (data.contains("SYSTEM_ACTIVE")) {
        objectPreviouslyDetected = false;
        return;
    }

    if (!gateActive)
        return;

    QRegularExpression regex(R"(distance:(\d+))");
    QRegularExpressionMatch match = regex.match(data);

    if (!match.hasMatch())
        return;

    int distance = match.captured(1).toInt();
    const int threshold = 15;

    bool objectDetectedNow = (distance > 0 && distance <= threshold);

    if (objectDetectedNow && !objectPreviouslyDetected)
    {
        objectPreviouslyDetected = true;

        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        QString msg = QString("[%1] Object detected at %2 cm")
                          .arg(timestamp)
                          .arg(distance);

        ui->textLogs->append(msg);
        logManager.saveLog(msg);
    }
}

void MainWindow::on_clearLogsButton_clicked()
{
    if (QMessageBox::question(
            this,
            "Confirmation",
            "Are you sure you want to clear all logs?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::No)
        return;

    ui->textLogs->clear();

    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString msg = QString("[%1] Logs cleared by user.").arg(timestamp);

    logManager.saveLog(msg);
}

void MainWindow::on_saveLogsButton_clicked()
{
    QString logContent = ui->textLogs->toPlainText();

    if (logContent.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "There are no logs to save.");
        return;
    }

    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Save Logs As",
        QDir::homePath() + "/logs.txt",
        "Text Files (*.txt);;All Files (*)"
        );

    if (filePath.isEmpty())
        return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Could not save the file.");
        return;
    }

    QTextStream out(&file);
    out << logContent;
    file.close();

    QMessageBox::information(this, "Success", "Logs saved at:\n" + filePath);
}

void MainWindow::on_aboutButton_clicked()
{
    AboutDialog *dialog = new AboutDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->exec();
}
