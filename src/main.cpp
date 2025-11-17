#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "appcontroller.h"
#include <QQuickImageProvider>  // 🔹 추가

class CameraImageProvider : public QQuickImageProvider
{
public:
    explicit CameraImageProvider(AppController *controller)
        : QQuickImageProvider(QQuickImageProvider::Image),
        m_controller(controller)
    {}

    QImage requestImage(const QString &id, QSize *size,
                        const QSize &requestedSize) override
    {
        Q_UNUSED(id)
        Q_UNUSED(requestedSize)

        if (!m_controller)
            return QImage();

        QImage img = m_controller->lastFrame();
        if (size)
            *size = img.size();
        return img;
    }

private:
    AppController *m_controller;
};


int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    AppController controller;
    engine.rootContext()->setContextProperty("appController", &controller);

    engine.addImageProvider("camera", new CameraImageProvider(&controller));

    const QUrl url(u"qrc:/ExoID/qml/Main.qml"_qs);
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}


