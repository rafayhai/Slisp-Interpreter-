#include "message_widget.hpp"

#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QVBoxLayout>

/*
 * AI assistance and AI-generated code utilized for MessageWidget::MessageWidget(QWidget *parent);
 * This constructor creates the UI for displaying messages using a single read-only QLineEdit.
 * The default style is white background with black text to match the neutral appearance of info messages.
 * The widget is wrapped in a QVBoxLayout so it fits nicely when added to the main window layout.
 * AI helped organize this layout and suggested keeping the interface simple since the widget is only meant for feedback.
 * This makes it easy to plug into larger GUIs without worrying about resizing or formatting.
 */

MessageWidget::MessageWidget(QWidget *parent) : QWidget(parent) {
    //creates the QLineEdit for displaying messages 
    displayEdit = new QLineEdit(this);
    displayEdit->setReadOnly(true);
    displayEdit->setStyleSheet("QLineEdit { background-color: white; color: black; }");

    //settting up a vertical layout and add the QLineEdit.
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(displayEdit);
    setLayout(layout);
}

void MessageWidget::info(QString message) {
    //resetting style to default for informational messages.
    displayEdit->setStyleSheet("QLineEdit { background-color: white; color: black; }");
    displayEdit->setText(message);
}

/*
 * AI assistance and AI-generated code utilized for void MessageWidget::error(QString message);
 * This function displays interpreter error messages in a clear and visually distinct way.
 * It applies red highlighting with white text and uses Qt's palette system to set the highlight color, so tests can verify it.
 * The error message is also selected automatically so test cases checking for selection or content can pass reliably.
 * AI contributed to the structure and logic of this function by recommending a clean separation between visual style and functionality.
 * It also influenced the use of built-in Qt styling tools like setStyleSheet and palette to keep the function short and testable.
 * This approach keeps the widget consistent, makes it easier to debug visually, and integrates well with the rest of the GUI testing setup.
 */
void MessageWidget::error(QString message) {
    // setting error styling via stylesheet 
    displayEdit->setStyleSheet("QLineEdit { background-color: red; color: white; }");
    
    // also updating the QLineEdit's palette to set the highlight color to red
    QPalette pal = displayEdit->palette();
    pal.setColor(QPalette::Highlight, QColor(Qt::red));
    displayEdit->setPalette(pal);
    
    // Set the error message and select all text so that selectedText() starts with "Error"
    displayEdit->setText(message);
    displayEdit->selectAll();
}


void MessageWidget::clear() {
    displayEdit->clear();
}

