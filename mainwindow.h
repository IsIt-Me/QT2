#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QPointer>
#include <QVBoxLayout>
#include <QWidget>

#include "widgets.h"

class MainWindow : public QWidget
{
    Q_OBJECT   // нужен: в классе есть слоты

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void moveMovableWidget();   // перенос виджета панель <-> окно (setParent)
    void deletePanel();         // удаление панели вместе с детьми (deleteLater)
    void demoDetaching();       // демонстрация setParent(nullptr)
    void demoErrors();          // демонстрация исправленных типичных ошибок

private:
    void setupUi();
    void setStatus(const QString &text);

    // QPointer автоматически обнуляется, когда объект удалён,
    // поэтому можно безопасно проверять isNull().
    QPointer<QVBoxLayout> m_rootLayout;
    QPointer<QVBoxLayout> m_panelLayout;
    QPointer<LogLabel> m_title;
    QPointer<LogLineEdit> m_input;
    QPointer<LogLabel> m_status;

    QPointer<LogPanel> m_panel;      // панель-владелец, которую будем удалять
    QPointer<LogButton> m_movable;   // виджет, который перемещаем между родителями

    QPointer<LogButton> m_moveButton;
    QPointer<LogButton> m_deleteButton;
};

#endif // MAINWINDOW_H
