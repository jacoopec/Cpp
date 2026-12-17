#ifndef SPECIALBUTTON_H
#define SPECIALBUTTON_H

#include <QPushButton>
#include <QEnterEvent>
#include <QEvent>

class SpecialButton : public QPushButton
{
    Q_OBJECT

    public:
        using QPushButton::QPushButton;

    signals:
        void hovered(bool inside);

    protected:
        void enterEvent(QEnterEvent *event) override;
        void leaveEvent(QEvent *event) override;
        void mouseDoubleClickEvent(QMouseEvent *event)  override;
        void mousePressEvent(QMouseEvent *event)override;
};

#endif // HOVERBUTTON_H