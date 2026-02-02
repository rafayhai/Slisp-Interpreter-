#include <string>
#include <iostream>

#include <QApplication>
#include <QDebug>

#include "main_window.hpp"

constexpr int NUM1 = 800;
constexpr int NUM2 = 600;
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    std::string filename;

    if (argc == 2) {
        filename = argv[1];
    }
    if (argc > 2) {
        std::cerr << "Error: invalid number of arguments to sldraw" << std::endl;
        return EXIT_FAILURE;
    }

    MainWindow w(filename);
    w.setMinimumSize(NUM1, NUM2);
    w.show();

    return QApplication::exec();
}
