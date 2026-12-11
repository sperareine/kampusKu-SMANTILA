#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QFile>
#include <QJsonDocument>
#include <QVariantList>
#include <QDebug>
#include <QQuickStyle>

QVariantList loadJson(const QString &path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open" << path;
        return {};
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) {
        qWarning() << path << "is not valid JSON";
        return {};
    }

    return doc.toVariant().toList();
}

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle("Universal");
    qDebug() << "style:" << QQuickStyle::name();

    QVariantList universities = loadJson(":/qt/qml/KampusKu_Qt/universities.json");
    QVariantList faq = loadJson(":/qt/qml/KampusKu_Qt/faq.json");
    qDebug() << "universities:" << universities.size() << "faq:" << faq.size();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("universities", universities);
    engine.rootContext()->setContextProperty("faq", faq);
    engine.loadFromModule("KampusKu", "Main");

    return app.exec();
}
