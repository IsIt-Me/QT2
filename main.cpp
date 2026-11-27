#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Окно создаётся на стеке функции main: оно — корень дерева объектов.
    // При выходе из main окно уничтожится, а вместе с ним все его дети.
    MainWindow window;
    window.show();

    // Цикл событий: без него не работают deleteLater(), клики и перерисовка.
    return app.exec();
}
