#include "logmanager.h"
#include <QFile>
#include <QTextStream>

void LogManager::saveLog(const QString &msg)
{
    QFile file("logs.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << msg << "\n";
        file.close();
    }
}
