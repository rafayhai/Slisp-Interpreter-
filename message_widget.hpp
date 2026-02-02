#ifndef MESSAGE_WINDOW_HPP
#define MESSAGE_WINDOW_HPP

#include <QString>
#include <QWidget>

class QLineEdit;

class MessageWidget : public QWidget {
    Q_OBJECT

public:
    MessageWidget(QWidget *parent = nullptr);
    void info(QString message);
    void error(QString message);
    void clear();

private:
    QLineEdit *displayEdit;
};

#endif
