#include <QApplication>

#include "editor_window.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    EditorWindow window;
    window.show();
    return application.exec();
}
