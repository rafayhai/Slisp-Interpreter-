#include "repl_widget.hpp"

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QLayout>
#include <QKeyEvent>
#include <QVBoxLayout>

/*
 * AI assistance and AI-generated code utilized for REPLWidget::REPLWidget(QWidget *parent);
 * This constructor sets up the REPL widget, which is the user input interface for the interpreter.
 * It uses a single line QLineEdit with a placeholder prompt, and a vertical layout to keep it centered and simple.
 * AI helped guide the minimal layout and the decision to only use one input field to match the lightweight REPL behavior.
 * The returnPressed signal is connected to a local slot for handling user input, making it easy to extend or reuse.
 * Overall, the design keeps the REPL modular and ready to plug into other GUI components.
 */


REPLWidget::REPLWidget(QWidget *parent) : QWidget(parent) {
    //creating the QLineEdit for user input.
    inputLine = new QLineEdit(this);
    inputLine->setPlaceholderText("Enter expression...");

    //setting up a vertical layout and add the QLineEdit.
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(inputLine);
    setLayout(layout);

    //Connect the QLineEdit's returnPressed signal to the changed() slot.
    connect(inputLine, &QLineEdit::returnPressed, this, &REPLWidget::changed);
}


void REPLWidget::changed() {
    // retrieve the text from inputLine and trim it.
    QString entry = inputLine->text().trimmed();
    if (!entry.isEmpty()) {
        emit lineEntered(entry);
        inputLine->clear();
    }
}