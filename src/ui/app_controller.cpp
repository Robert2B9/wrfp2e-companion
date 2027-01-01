#include "app_controller.hpp"

namespace companion::ui {

AppController::AppController(const application::AppInfo &info, QObject *parent)
    : QObject(parent), m_title(QString::fromStdString(info.name)),
      m_version(QString::fromStdString(info.version)) {}

QString AppController::title() const {
    return m_title;
}

QString AppController::version() const {
    return m_version;
}

} // namespace companion::ui
