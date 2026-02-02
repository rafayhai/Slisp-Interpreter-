#include "main_window.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <QVBoxLayout>
#include <QCoreApplication> 

#include "message_widget.hpp"
#include "canvas_widget.hpp"
#include "repl_widget.hpp"
#include "interpreter_semantic_error.hpp"




MainWindow::MainWindow(QWidget *parent) : MainWindow("", parent) {
    
}

/*
 * AI assistance and AI-generated code utilized for MainWindow::MainWindow(std::string filename, QWidget *parent);
 * This constructor sets up the GUI layout and connects all parts of the interpreter system.
 * It builds the main vertical layout, adds the message, canvas, and REPL widgets, and wires them together using Qt's signal slot system.
 * AI guided the modular widget design and emphasized separating concerns, each widget handles one part of the interface.
 * The interpreter is also connected here, with slots for graphics, messages, and errors all routed to the proper components.
 * If a script filename is passed, the interpreter will try to run it on startup, and display an error if it can't be opened.
 * AI also suggested using QCoreApplication::processEvents later to force UI updates, and QFile streams to safely read in content.
 * Overall, AI influenced the clear structure, error handling, and flexibility of using this constructor with or without a file.
 */


MainWindow::MainWindow(std::string filename, QWidget *parent)
    : QWidget(parent)
{
    //creating the main layout 
    QVBoxLayout *layout = new QVBoxLayout();

    //child widgets
    messageWidget = new MessageWidget(this);
    canvasWidget  = new CanvasWidget(this);
    replWidget    = new REPLWidget(this);

    //add them to the layout
    layout->addWidget(messageWidget);
    layout->addWidget(canvasWidget);
    layout->addWidget(replWidget);

    //set this layout on MainWindow
    setLayout(layout);

    //instantiate our QtInterpreter for graphical evaluation
    qtInterp = new QtInterpreter(this);

  
    //When qtInterpreter produces a graphic, add it to the canvas.
    connect(qtInterp, &QtInterpreter::drawGraphic,
            canvasWidget, &CanvasWidget::addGraphic);
    //When qtInterpreter produces info or error messages, display them.
    connect(qtInterp, &QtInterpreter::info,
            messageWidget, &MessageWidget::info);
    connect(qtInterp, &QtInterpreter::error,
            messageWidget, &MessageWidget::error);

    //connect the REPLs signal to handle user input.
    connect(replWidget, &REPLWidget::lineEntered,
            this, &MainWindow::handleLineEntered);

    //if a script filename is given, attempt to parse and evaluate it using qtInterp.
    if(!filename.empty()) {
        std::ifstream infile(filename);
        if(!infile) {
            messageWidget->error("Cannot open file: " + QString::fromStdString(filename));
        }
        else {
            //reading the file content into a string.
            std::stringstream buffer;
            buffer << infile.rdbuf();
            std::string fileContent = buffer.str();

            //using qtInterp for evaluation.
            qtInterp->parseAndEvaluate(QString::fromStdString(fileContent));
            messageWidget->info("Loaded script: " + QString::fromStdString(filename));
        }
    }
}

/*
 * AI assistance and AI-generated code utilized for void MainWindow::handleLineEntered(const QString &entry);
 * This function handles user input from the REPL widget and evaluates it using the interpreter.
 * After evaluation, if the input contains the word "define", the canvas is cleared to restore the environment.
 * AI recommended using a case-insensitive check here and including a manual event loop update to force scene refresh.
 * This makes the interface feel more responsive when definitions are used, especially in scripts.
 * The design keeps REPL interactions clean without modifying deeper interpreter logic.
 */

void MainWindow::handleLineEntered(const QString &entry)
{
    qtInterp->parseAndEvaluate(entry);

    //If the input contains a definition, clear the canvas (restore the environment)
    if (entry.contains("define", Qt::CaseInsensitive)) {
         canvasWidget->clearScene();
         QCoreApplication::processEvents(); 
    }
}
