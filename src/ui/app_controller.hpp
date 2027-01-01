#pragma once

#include "companion/application/app_info.hpp"

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace companion::ui {

/// Controller for the main window: turns what the application layer says into something
/// the view can show. Gets everything it needs through the constructor.
class AppController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Made in C++ and handed to the view")
    Q_PROPERTY(QString title READ title CONSTANT)
    Q_PROPERTY(QString version READ version CONSTANT)

  public:
    explicit AppController(const application::AppInfo &info, QObject *parent = nullptr);

    [[nodiscard]] QString title() const;
    [[nodiscard]] QString version() const;

  private:
    QString m_title;
    QString m_version;
};

} // namespace companion::ui
