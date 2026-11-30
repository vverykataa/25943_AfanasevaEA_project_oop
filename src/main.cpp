#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;

    window.setWindowTitle("Система учёта посещаемости");
    window.resize(600, 400);

    QVBoxLayout *layout = new QVBoxLayout(&window);

    QLabel *title = new QLabel(
        "Система учёта посещаемости учебных занятий"
    );

    title->setAlignment(Qt::AlignCenter);

    QPushButton *button = new QPushButton("Начать работу");

    layout->addWidget(title);
    layout->addWidget(button);

    QObject::connect(button, &QPushButton::clicked,
                     title, [title]()
    {
        title->setText("Приложение успешно работает!");
    });

    window.show();

    return app.exec();
}