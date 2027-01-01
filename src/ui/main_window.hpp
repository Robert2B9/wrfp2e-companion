#pragma once

class QQmlApplicationEngine;

namespace companion::ui {

class AppController;

/// Opens the main window. The controller must live longer than the engine.
/// @return false if the view could not be loaded; Qt has then logged why
[[nodiscard]] bool openMainWindow(QQmlApplicationEngine &engine, AppController &controller);

} // namespace companion::ui
