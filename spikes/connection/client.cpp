// Throwaway test: the same program, built for the PC and for the browser.
// It says hello to the host, and confirms when the greeting comes back.
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QSysInfo>
#include <QUrl>
#include <QWebSocket>
#ifdef Q_OS_WASM
#include <emscripten/val.h>
#endif

class Connection : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString status MEMBER m_status NOTIFY changed)

  public:
    Connection() {
        connect(&m_socket, &QWebSocket::connected, this,
                [this] { m_socket.sendTextMessage("hello " + kind()); });
        connect(&m_socket, &QWebSocket::textMessageReceived, this, [this](const QString &message) {
            if (message == "welcome " + kind()) {
                m_socket.sendTextMessage("confirmed " + kind());
                show("It works. The host answered: " + message);
            }
        });
        connect(&m_socket, &QWebSocket::disconnected, this, [this] {
            if (!m_status.startsWith("It works")) {
                show("No contact. " + m_socket.errorString());
            }
        });
    }

    Q_INVOKABLE void open(const QString &host) {
        show("Connecting to " + host + " ...");
        m_socket.open(QUrl("ws://" + host + ":8765"));
    }

    static QString kind() {
#ifdef Q_OS_WASM
        return "wasm";
#else
        return QSysInfo::productType() == "windows" ? "windows" : "desktop";
#endif
    }

  signals:
    void changed();

  private:
    void show(const QString &status) {
        m_status = status;
        qInfo().noquote() << status;
        emit changed();
    }

    QWebSocket m_socket;
    QString m_status = "Not connected";
};

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    Connection connection;

    // The PC program takes the host's address as an argument. The page uses the address
    // it was fetched from, which is right when the host's PC also serves the page.
    QString host = app.arguments().value(1, "localhost");
#ifdef Q_OS_WASM
    host = QString::fromStdString(
        emscripten::val::global("location")["hostname"].as<std::string>());
#endif

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("connection", &connection);
    engine.rootContext()->setContextProperty("firstHost", host);
    engine.load(QUrl("qrc:/Client.qml"));
    if (engine.rootObjects().isEmpty()) {
        return 2;
    }
    connection.open(host);
    return app.exec();
}

#include "client.moc"
