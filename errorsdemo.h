#ifndef ERRORSDEMO_H
#define ERRORSDEMO_H

class QWidget;

// Разбор типичных ошибок setParent()/удаления объектов.
// Для каждой ошибки в errorsdemo.cpp в комментарии приведён НЕПРАВИЛЬНЫЙ код
// (его не запускаем — он может уронить программу), а функция выполняет
// ПРАВИЛЬНУЮ версию и печатает в консоль, что произошло.
namespace ErrorsDemo {

// Ошибка 1. Стековый объект как ребёнок кучного родителя.
void stackChildFixed();

// Ошибка 2. Потеря владельца после setParent(nullptr) -> утечка памяти.
void detachWithoutDeleteFixed();

// Ошибка 3. Использование указателя на ребёнка после удаления родителя.
void danglingPointerFixed(QWidget *owner);

// Ошибка 4. Перенос виджета в другой layout только через setParent().
void wrongLayoutMoveFixed(QWidget *owner);

} // namespace ErrorsDemo

#endif // ERRORSDEMO_H
