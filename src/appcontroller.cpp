#include "appcontroller.h"
#include <QCoreApplication>
#include <QDir>

// OpenCV 디버그 창용
#include <opencv2/opencv.hpp>

AppController::AppController(QObject *parent)
    : QObject(parent),
    m_camera(this),
    m_analyzer(m_config)
{
    const QString cfgPath = QDir(QCoreApplication::applicationDirPath())
    .filePath("protocol_config.json");
    m_config.loadFromJson(cfgPath);

    // 타이머를 33ms (약 30fps)로 설정
    m_timer.setInterval(33);
    connect(&m_timer, &QTimer::timeout, this, &AppController::onTick);

    setSumText("sum: 0");
    setProgress(0);
    setRunning(false);
}

void AppController::start()
{
    if (m_running)
        return;

    // 🔹 OpenCV 카메라 열기 (0번 웹캠)
    if (!m_camera.open(0)) {
        setSumText("Camera open failed");
        return;
    }

    m_counter = 0;
    m_timer.start();
    setRunning(true);
}

void AppController::stop()
{
    if (!m_running)
        return;

    m_timer.stop();
    m_camera.close();
    setRunning(false);

}

void AppController::powerOff()
{
    stop();
    emit powerOffRequested();
}

void AppController::onTick()
{
    if (!m_running)
        return;

    cv::Mat bgr;
    if (!m_camera.read(bgr))
        return;

    if (bgr.empty())
        return;

    // 🔹 프레임 크기 업데이트
    int w = bgr.cols;
    int h = bgr.rows;
    if (w != m_frameWidth || h != m_frameHeight) {
        m_frameWidth = w;
        m_frameHeight = h;
        emit frameGeometryChanged();
    }

    // 🔹 그레이 변환
    cv::Mat gray;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

    // 🔹 중앙 100x100 ROI (ProtocolConfig 사용 가능)
    int roiW = m_config.roiWidth;   // 기본 100
    int roiH = m_config.roiHeight;  // 기본 100

    roiW = std::min(roiW, w);
    roiH = std::min(roiH, h);

    int cx = w / 2;
    int cy = h / 2;
    int roiX = std::max(0, cx - roiW / 2);
    int roiY = std::max(0, cy - roiH / 2);

    if (roiX + roiW > w) roiX = w - roiW;
    if (roiY + roiH > h) roiY = h - roiH;

    cv::Rect roiRect(roiX, roiY, roiW, roiH);
    cv::Mat roi = gray(roiRect);

    // 🔹 ROI 안에서 가장 밝은 줄 찾기
    int bestRow = -1;
    double bestSum = -1.0;

    for (int y = 0; y < roiH; ++y) {
        const uchar *rowPtr = roi.ptr<uchar>(y);
        double rowSum = 0.0;
        for (int x = 0; x < roiW; ++x)
            rowSum += rowPtr[x];

        if (rowSum > bestSum) {
            bestSum = rowSum;
            bestRow = y;
        }
    }

    int newWaterY = -1;
    if (bestRow >= 0)
        newWaterY = roiY + bestRow;   // 프레임 전체 기준 Y 좌표

    if (newWaterY != m_waterLevelY) {
        m_waterLevelY = newWaterY;
        emit waterLevelChanged();
    }

    // 🔹 QML 표시용 RGB QImage 생성
    cv::Mat rgb;
    cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB);

    m_lastFrame = QImage(
                      rgb.data,
                      rgb.cols,
                      rgb.rows,
                      static_cast<int>(rgb.step),
                      QImage::Format_RGB888
                      ).copy();

    m_frameVersion++;
    emit frameUpdated();

    // 🔹 예전 sum/progress 더미 로직은 그대로
    m_counter += 5;
    if (m_counter > 100)
        m_counter = 0;

    setSumText(QStringLiteral("sum: %1").arg(m_counter));
    setProgress(m_counter);
}



void AppController::setSumText(const QString &text)
{
    if (m_sumText == text)
        return;
    m_sumText = text;
    emit sumTextChanged();
}

void AppController::setProgress(int value)
{
    if (m_progress == value)
        return;
    m_progress = value;
    emit progressChanged();
}

void AppController::setRunning(bool value)
{
    if (m_running == value)
        return;
    m_running = value;
    emit runningChanged();
}

QImage AppController::lastFrame() const
{
    return m_lastFrame;
}
