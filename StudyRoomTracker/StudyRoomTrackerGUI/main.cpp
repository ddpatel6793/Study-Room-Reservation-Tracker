#include "StudyRoomTrackerGUI.h"
#include <QtWidgets/QApplication>
#include <exception>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    try {
        StudyRoomTrackerGUI window;
        window.show();
        return app.exec();
    }
    catch (const std::exception& e) {
        return 1;
    }
}