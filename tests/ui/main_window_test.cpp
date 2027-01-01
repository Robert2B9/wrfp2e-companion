// Opens the real window without a screen, to catch mistakes in QML, which the compiler
// doesn't see.
#include "app_controller.hpp"
#include "main_window.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QWindow>
#include <QtQml/qqmlextensionplugin.h>
#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>

Q_IMPORT_QML_PLUGIN(CompanionPlugin)

TEST_CASE("The main window opens and shows what the controller says") {
    companion::ui::AppController controller({.name = "Test name", .version = "1.2.3"});
    QQmlApplicationEngine engine;

    REQUIRE(companion::ui::openMainWindow(engine, controller));

    const auto *window = qobject_cast<QWindow *>(engine.rootObjects().constFirst());
    REQUIRE(window != nullptr);
    CHECK(window->title() == "Test name");
}

int main(int argc, char *argv[]) {
    const QGuiApplication app(argc, argv); // Qt needs this before any window
    return Catch::Session().run(argc, argv);
}
