#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "sqlmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    SqlModel *myModel = new SqlModel();
    QStringList tables;

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty("myBackendModel", myModel);
    engine.rootContext()->setContextProperty("tableListModel", tables);

    const QUrl url(u"qrc:/DBManager/Main.qml"_qs);
    engine.load(url);

    return app.exec();
}
