#include "main_window.hpp"

#include "app_controller.hpp"

#include <QQmlApplicationEngine>
#include <QUrl>
#include <QVariant>

namespace companion::ui {

bool openMainWindow(QQmlApplicationEngine &engine, AppController &controller) {
    engine.setInitialProperties({{"controller", QVariant::fromValue(&controller)}});
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/Companion/Main.qml")));
    return !engine.rootObjects().isEmpty();
}

} // namespace companion::ui
