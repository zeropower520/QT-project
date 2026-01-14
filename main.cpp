#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setApplicationName("社区医疗信息管理系统");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("MedicalSystem");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
