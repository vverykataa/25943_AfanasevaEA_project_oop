#include <QApplication>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>
#include <stdexcept>
#include "MainWindow.h"
#include "repositories/SQLiteRepository.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("AttendanceSystem");

    try
    {
        QString dataPath =
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
            );

        if (dataPath.isEmpty() ||
            !QDir().mkpath(dataPath))
        {
            throw std::runtime_error(
                "Cannot create data folder"
            );
        }

        QString fileName =
            QDir(dataPath).filePath("attendance.db");

        SQLiteRepository repository(
            fileName.toStdString()
        );

        MainWindow window(repository);

        window.show();

        return app.exec();
    }
    catch (const std::exception &error)
    {
        QMessageBox::critical(
            nullptr,
            "Error",
            QString::fromUtf8(error.what())
        );

        return 1;
    }
}