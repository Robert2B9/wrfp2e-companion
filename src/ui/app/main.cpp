// Composition root: the one place where the parts are created and connected.
#include "app_controller.hpp"
#include "companion/application/app_info.hpp"
#include "main_window.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml/qqmlextensionplugin.h>

Q_IMPORT_QML_PLUGIN(CompanionPlugin)

int main(int argc, char *argv[]) {
    const QGuiApplication app(argc, argv);

    // Destroyed in reverse order: the engine with its window first, then the controller.
    companion::ui::AppController controller(companion::application::appInfo());
    QQmlApplicationEngine engine;

    if (!companion::ui::openMainWindow(engine, controller)) {
        return 1;
    }
    return QGuiApplication::exec();
}
