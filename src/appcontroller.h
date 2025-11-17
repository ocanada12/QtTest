#include <QObject>
#include <QTimer>
#include <QString>
#include <QImage>          // 🔹 추가
#include <opencv2/opencv.hpp>   // 🔹 추가

#include "protocolconfig.h"
#include "cameramodel.h"
#include "videoanalyzer.h"

class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString sumText READ sumText NOTIFY sumTextChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(int frameVersion READ frameVersion NOTIFY frameUpdated)   // 🔹 추가

    // 🔹 프레임 크기 & 수면 레벨을 QML로 노출
    Q_PROPERTY(int frameWidth READ frameWidth NOTIFY frameGeometryChanged)
    Q_PROPERTY(int frameHeight READ frameHeight NOTIFY frameGeometryChanged)
    Q_PROPERTY(int waterLevelY READ waterLevelY NOTIFY waterLevelChanged)


public:
    explicit AppController(QObject *parent = nullptr);

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void powerOff();

    QString sumText() const { return m_sumText; }
    int progress() const { return m_progress; }
    bool running() const { return m_running; }

    int frameVersion() const { return m_frameVersion; }   // 🔹 추가
    QImage lastFrame() const;                             // 🔹 추가

    int frameWidth() const { return m_frameWidth; }
    int frameHeight() const { return m_frameHeight; }
    int waterLevelY() const { return m_waterLevelY; }


signals:
    void sumTextChanged();
    void progressChanged();
    void runningChanged();
    void powerOffRequested();
    void frameUpdated();                                  // 🔹 추가

    void frameGeometryChanged();   // 🔹 frameWidth/Height 변화
    void waterLevelChanged();      // 🔹 waterLevelY 변화


private slots:
    void onTick();

private:
    void setSumText(const QString &text);
    void setProgress(int value);
    void setRunning(bool value);

    ProtocolConfig m_config;
    CameraModel m_camera;
    VideoAnalyzer m_analyzer;

    QTimer m_timer;
    QString m_sumText;
    int m_progress = 0;
    bool m_running = false;
    int m_counter = 0;

    QImage m_lastFrame;           // 🔹 최근 프레임
    int m_frameVersion = 0;       // 🔹 프레임 버전 (QML 새로고침용)

    int m_frameWidth = 0;
    int m_frameHeight = 0;
    int m_waterLevelY = -1;   // 없을 때는 -1
};
