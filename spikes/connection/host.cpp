// Throwaway test: accepts WebSocket connections and greets everybody who says hello.
//   host                            runs until stopped, for trying by hand
//   host --expect wasm --timeout 60 ends with 0 once a client of that kind has confirmed
//                                   the greeting, with 1 if none has in time
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QTextStream>
#include <QTimer>
#include <QWebSocket>
#include <QWebSocketServer>

namespace {
void say(const QString &text) {
    QTextStream(stdout) << text << Qt::endl;
}
} // namespace

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    QCommandLineParser options;
    options.addHelpOption();
    options.addOption({"port", "Port to listen on.", "port", "8765"});
    options.addOption({"expect", "Kind of client to wait for.", "kind"});
    options.addOption({"timeout", "Seconds to wait for it.", "seconds", "60"});
    options.process(app);
    const QString expected = options.value("expect");

    QWebSocketServer server("connection test", QWebSocketServer::NonSecureMode);
    if (!server.listen(QHostAddress::Any, options.value("port").toUShort())) {
        say("Can't listen: " + server.errorString());
        return 2;
    }
    say(QString("Listening on port %1").arg(server.serverPort()));

    QObject::connect(&server, &QWebSocketServer::newConnection, &server, [&] {
        QWebSocket *client = server.nextPendingConnection();
        QObject::connect(client, &QWebSocket::disconnected, client, &QObject::deleteLater);
        QObject::connect(client, &QWebSocket::textMessageReceived, client,
                         [&app, client, expected](const QString &message) {
                             say("Received: " + message);
                             if (message.startsWith("hello ")) {
                                 client->sendTextMessage("welcome " + message.mid(6));
                             }
                             if (!expected.isEmpty() && message == "confirmed " + expected) {
                                 say("Both directions work for: " + expected);
                                 app.exit(0);
                             }
                         });
    });

    if (!expected.isEmpty()) {
        QTimer::singleShot(options.value("timeout").toInt() * 1000, &app, [&app] {
            say("Nobody confirmed in time.");
            app.exit(1);
        });
    }
    return app.exec();
}
