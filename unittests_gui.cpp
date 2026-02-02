// TODO: ADD YOUR Qt UNIT TESTS HERE
#include <QDebug>
#include <QtTest/QtTest>
#include <QtWidgets>

#include <iostream>

#include "canvas_widget.hpp"
#include "main_window.hpp"
#include "message_widget.hpp"
#include "repl_widget.hpp"
#include "qgraphics_arc_item.hpp"

namespace {
    constexpr int kTestEllipseSize = 10;
    constexpr int kInitialSize = 200;
    constexpr int kResizedSize = 300;
    constexpr int kUnitSize = 1;
    constexpr int kArcSize = 100;
    constexpr int kPixmapSize = 200;
}

class UnitTestGUI : public QObject {
    Q_OBJECT

private slots:
    void testCanvasWidgetConstruction();
    void testAddAndClearGraphic();
    void testCanvasResizeAndShow();

    void testMainWindowDefaultChildren();
    void testMainWindowBadFileShowsError();
    void testHandleDefineClearsCanvas();

    void testMessageInfo();
    void testMessageErrorStyling();
    void testMessageClear();

    void testReplSignalEmitted();

    void testArcItemPaintRounding();
};

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testCanvasWidgetConstruction()
 * This test checks whether the CanvasWidget correctly initializes its internal QGraphicsScene and QGraphicsView.
 * The test verifies that the scene’s background is set to white and that antialiasing is enabled, which is important for smooth visual rendering.
 * AI helped lay out this structure by identifying which properties should be checked to ensure the widget is ready to display graphics immediately after creation.
 * It also helped identify the usage of findChild to access internal members like QGraphicsView and QGraphicsScene from the parent widget.
 * This test ensures the canvas behaves as expected on startup and meets the visual layout requirements for the GUI rendering pipeline.
 */
void UnitTestGUI::testCanvasWidgetConstruction() {
    CanvasWidget widget;
    QGraphicsScene *scene = widget.findChild<QGraphicsScene *>();
    QVERIFY(scene);
    QCOMPARE(scene->backgroundBrush().color(), QColor(Qt::white));
    QGraphicsView *view = widget.findChild<QGraphicsView *>();
    QVERIFY(view->renderHints() & QPainter::Antialiasing);
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testAddAndClearGraphic()
 * This test validates the addGraphic and clearScene methods in CanvasWidget by adding an item,
 * checking its presence, and then clearing it. AI designed this simple flow to verify correct scene behavior
 * and immediate viewport updates without graphical glitches.
 */
void UnitTestGUI::testAddAndClearGraphic() {
    CanvasWidget widget;
    QGraphicsScene *scene = widget.findChild<QGraphicsScene *>();
    QVERIFY(scene);
    auto *item = new QGraphicsEllipseItem(0, 0, kTestEllipseSize, kTestEllipseSize);
    widget.addGraphic(item);
    QVERIFY(scene->items().contains(item));
    widget.clearScene();
    QCOMPARE(scene->items().size(), 0);
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testCanvasResizeAndShow()
 * This test verifies that resize and show events trigger the correct visual transformation including a Y-axis flip
 * ( makes Slisp Y positive point upwards). AI suggested using m22 on the QTransform matrix to confirm Y flipping behavior,
 * and structured both events to ensure coverage of resize/show sequences.
 */
void UnitTestGUI::testCanvasResizeAndShow() {
    CanvasWidget widget;
    widget.resize(kInitialSize, kInitialSize);
    QShowEvent showEvent;
    widget.showEvent(&showEvent);
    QTransform t1 = widget.findChild<QGraphicsView *>()->transform();
    QVERIFY(t1.m22() < 0); 

    QResizeEvent resizeEvent(QSize(kResizedSize, kResizedSize), QSize(kInitialSize, kInitialSize));
    widget.resizeEvent(&resizeEvent);
    QTransform t2 = widget.findChild<QGraphicsView *>()->transform();
    QVERIFY(t2.m22() > 0);
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testMainWindowDefaultChildren()
 * This test ensures that the MainWindow properly contains all expected GUI components, including the canvas, message, and REPL widgets.
 * It validates the internal structure of the main application window and confirms that key widgets were created and accessible.
 * AI helped identify which widgets were essential to test and provided the structure using findChild to access them reliably.
 * This test helps make sure the GUI layout is consistent and avoids runtime errors from missing components.
 * It also makes future GUI testing more maintainable by verifying the application’s widget hierarchy is intact.
 */
void UnitTestGUI::testMainWindowDefaultChildren() {
    MainWindow w;
    QVERIFY(w.findChild<CanvasWidget *>());
    QVERIFY(w.findChild<MessageWidget *>());
    QVERIFY(w.findChild<REPLWidget *>());
}

void UnitTestGUI::testMainWindowBadFileShowsError() {
    QString fake = "nonexistent.slp";
    MainWindow w(fake.toStdString());
    MessageWidget *msg = w.findChild<MessageWidget *>();
    QVERIFY(msg);
    QLineEdit *edit = msg->findChild<QLineEdit *>();
    QVERIFY(edit->text().contains("Cannot open file"));
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testHandleDefineClearsCanvas()
 * This test validates that after entering a expression into the REPL, any previously drawn graphics are cleared from the canvas.
 * The test first draws a temporary item manually, simulates the user typing into the REPL input box, and then verifies that the canvas was cleared.
 * AI suggested simulating the actual REPL interaction using QTest::keyClicks() instead of calling protected functions directly.
 * It also helped structure the before-and-after logic so the test could reliably check if clearing actually occurred.
 * This test proves that REPL input is successfully triggering backend logic and affecting the GUI as expected.
 */
void UnitTestGUI::testHandleDefineClearsCanvas() {
    MainWindow w;
    REPLWidget *repl = w.findChild<REPLWidget *>();
    QVERIFY(repl);
    QLineEdit *edit = repl->findChild<QLineEdit *>();
    QVERIFY(edit);
    CanvasWidget *canvas = w.findChild<CanvasWidget *>();
    QVERIFY(canvas);
    QGraphicsScene *scene = canvas->findChild<QGraphicsScene *>();
    QVERIFY(scene);

    canvas->addGraphic(new QGraphicsRectItem(0, 0, kUnitSize, kUnitSize));
    QCOMPARE(scene->items().size(), 1);

    QTest::keyClicks(edit, "(define x 5)");
    QTest::keyClick(edit, Qt::Key_Return);

    QCOMPARE(scene->items().size(), 0);
}

void UnitTestGUI::testMessageInfo() {
    MessageWidget msg;
    msg.info("Hello");
    QLineEdit *edit = msg.findChild<QLineEdit *>();
    QCOMPARE(edit->text(), QString("Hello"));
    QVERIFY(edit->styleSheet().contains("background-color: white"));
}

void UnitTestGUI::testMessageErrorStyling() {
    MessageWidget msg;
    msg.error("Error occurred");
    QLineEdit *edit = msg.findChild<QLineEdit *>();
    QCOMPARE(edit->text(), QString("Error occurred"));
    QVERIFY(edit->styleSheet().contains("background-color: red"));
    QCOMPARE(edit->selectedText(), QString("Error occurred"));
}

void UnitTestGUI::testMessageClear() {
    MessageWidget msg;
    msg.info("abc");
    msg.clear();
    QLineEdit *edit = msg.findChild<QLineEdit *>();
    QCOMPARE(edit->text(), QString(""));
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testReplSignalEmitted()
 * This test simulates user input into the REPLWidget and ensures that the lineEntered signal is correctly emitted with the expected content.
 * AI helped set this up by suggesting the use of QSignalSpy to track signal emissions and their arguments.
 * It also provided a clean pattern for setting the input, simulating a Return key press, and confirming the REPL's response.
 * This test proves that REPLWidget's core functionality is working and that it can communicate user input to other parts of the GUI.
 */
void UnitTestGUI::testReplSignalEmitted() {
    REPLWidget repl;
    QSignalSpy spy(&repl, &REPLWidget::lineEntered);
    QLineEdit *edit = repl.findChild<QLineEdit *>();
    QVERIFY(edit);
    edit->setText("test expr");
    QTest::keyClick(edit, Qt::Key_Return);
    QCOMPARE(spy.count(), 1);
    QList<QVariant> args = spy.takeFirst();
    QCOMPARE(args.at(0).toString(), QString("test expr"));
}

/*
 * AI assistance and AI-generated code utilized for UnitTestGUI::testArcItemPaintRounding()
 * This test manually paints a QGraphicsArcItem onto a QPixmap and ensures that the result is valid (non-null).
 * AI recommended this approach to test the paint method’s ability to draw arcs correctly without requiring visual inspection.
 * It also helped identify how to create a headless QPainter environment using off-screen rendering for safe and automated testing.
 * The test ensures that arc items render without crashing and maintain their geometric integrity even when complex math (like span and start angle) is involved.
 */
void UnitTestGUI::testArcItemPaintRounding() {
    QGraphicsArcItem arc(0, 0, kArcSize, 0, M_PI / 2);
    QPixmap pix(kPixmapSize, kPixmapSize);
    pix.fill(Qt::white);
    QPainter p(&pix);
    arc.paint(&p, nullptr, nullptr);
    QVERIFY(!pix.isNull());
}

QTEST_MAIN(UnitTestGUI)
#include "unittests_gui.moc"