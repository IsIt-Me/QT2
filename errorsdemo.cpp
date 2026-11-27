#include "errorsdemo.h"

#include "widgets.h"

#include <QDebug>
#include <QPointer>
#include <QVBoxLayout>
#include <QWidget>

namespace ErrorsDemo {

// ---------------------------------------------------------------------------
// Ошибка 1. Стековый объект как ребёнок кучного родителя.
//
// НЕПРАВИЛЬНО:
//     QWidget *parent = new QWidget;
//     QLabel child("Danger", parent);   // child на стеке, но родитель — parent
//     delete parent;                    // Qt вызовет delete для &child -> крах
//
// Правило: не делайте стековый объект ребёнком кучного родителя.
// ---------------------------------------------------------------------------
void stackChildFixed()
{
    qDebug() << "[ERR1] Правильно: и родитель, и ребёнок в куче";
    LogPanel *parent = new LogPanel("ERR1-parent");
    new LogLabel("ERR1-child (в куче)", parent);   // удалять вручную не нужно
    delete parent;                                 // ребёнок удалится автоматически
}

// ---------------------------------------------------------------------------
// Ошибка 2. Потеря владельца после setParent(nullptr).
//
// НЕПРАВИЛЬНО:
//     QWidget *widget = new QWidget(parent);
//     widget->setParent(nullptr);
//     // забыли удалить -> утечка памяти, деструктор не вызовется никогда
//
// Правило: после setParent(nullptr) объект независим — удалите его сами.
// ---------------------------------------------------------------------------
void detachWithoutDeleteFixed()
{
    qDebug() << "[ERR2] Правильно: отвязанный объект удаляется явно";
    LogPanel *owner = new LogPanel("ERR2-owner");
    LogLabel *child = new LogLabel("ERR2-child", owner);

    child->setParent(nullptr);
    qDebug() << "[ERR2] детей у owner после detach:" << owner->children().count();

    delete owner;   // child уже НЕ будет удалён вместе с owner...
    delete child;   // ...поэтому удаляем его вручную (в GUI-коде — deleteLater())
}

// ---------------------------------------------------------------------------
// Ошибка 3. Висячий указатель на ребёнка после удаления родителя.
//
// НЕПРАВИЛЬНО:
//     LogPanel  *panel  = new LogPanel("Panel", this);
//     LogButton *button = new LogButton("Child", panel);
//     delete panel;
//     button->setText("Crash?");   // button уже удалён -> неопределённое поведение
//
// Правило: если объект может умереть вместе с родителем — храните QPointer.
// ---------------------------------------------------------------------------
void danglingPointerFixed(QWidget *owner)
{
    qDebug() << "[ERR3] Правильно: QPointer обнуляется при удалении объекта";
    LogPanel *panel = new LogPanel("ERR3-panel", owner);
    panel->hide();
    QPointer<LogButton> button = new LogButton("ERR3-child", panel);

    qDebug() << "[ERR3] до удаления панели button.isNull() =" << button.isNull();
    delete panel;   // безопасно: мы не внутри сигнала этой панели
    qDebug() << "[ERR3] после удаления панели button.isNull() =" << button.isNull();

    if (!button.isNull()) {
        button->setText("Safe");   // сюда не попадём — объекта уже нет
    } else {
        qDebug() << "[ERR3] обращения к удалённой кнопке не было — краха нет";
    }
}

// ---------------------------------------------------------------------------
// Ошибка 4. Перенос виджета между layout только через setParent().
//
// НЕПРАВИЛЬНО:
//     widget->setParent(newParent);   // виджет не появится в новом layout
//                                     // и останется скрытым
// Правильный порядок: removeWidget -> setParent -> addWidget -> show.
// ---------------------------------------------------------------------------
void wrongLayoutMoveFixed(QWidget *owner)
{
    qDebug() << "[ERR4] Правильно: removeWidget -> setParent -> addWidget -> show";
    LogPanel *from = new LogPanel("ERR4-from", owner);
    LogPanel *to   = new LogPanel("ERR4-to", owner);
    from->hide();
    to->hide();

    auto *fromLayout = new QVBoxLayout(from);
    auto *toLayout   = new QVBoxLayout(to);

    LogLabel *label = new LogLabel("ERR4-moving", from);
    fromLayout->addWidget(label);

    fromLayout->removeWidget(label);
    label->setParent(to);
    toLayout->addWidget(label);
    label->show();

    qDebug() << "[ERR4] новый родитель:" << label->parentWidget()->objectName()
             << "| виджетов в новом layout:" << toLayout->count();

    from->deleteLater();
    to->deleteLater();   // label удалится вместе с новым владельцем
}

} // namespace ErrorsDemo
