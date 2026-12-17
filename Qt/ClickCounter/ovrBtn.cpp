#include "ovrBtn.h"

void SpecialButton::enterEvent(QEnterEvent *event)
{
    emit hovered(true);
    QPushButton::enterEvent(event);
}

void SpecialButton::leaveEvent(QEvent *event)
{
    emit hovered(false);
    QPushButton::leaveEvent(event);
}

void SpecialButton::mouseDoubleClickEvent(QMouseEvent *event) override
{
    emit doubleClicked();
    QPushButton::mouseDoubleClickEvent(event);
}

void SpecialButton::mousePressEvent(QMouseEvent *event) override
{
    if (event->button() == Qt::RightButton)
        emit rightClicked();

    QPushButton::mousePressEvent(event);
}