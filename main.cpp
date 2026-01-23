#include <QApplication>
#include <QPushButton>

#include "src/MainWindows.h"
#include "ElaApplication.h"
#include "src/Log/Log.h"
#include "src/FFmplayer/CameraDetector.h"

int main(int argc, char *argv[]) {

    QApplication app(argc, argv);
    ElaApplication::getInstance()->init();
    Log::init();
    LOG_INFO("FFMPlayer start");
    mainwindows*  m = new mainwindows();
    m->show();

    return app.exec();


}
