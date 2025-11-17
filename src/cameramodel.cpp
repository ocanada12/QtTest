#include "cameramodel.h"

CameraModel::CameraModel(QObject *parent)
    : QObject(parent)
{
}

bool CameraModel::open(int index)
{
    if (m_cap.isOpened())
        m_cap.release();

    // index 카메라 열기
    if (!m_cap.open(index)) {
        qWarning("CameraModel: failed to open camera %d", index);
        return false;
    }

    // 필요하면 해상도 설정
    m_cap.set(cv::CAP_PROP_FRAME_WIDTH,  640);
    m_cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    m_cap.set(cv::CAP_PROP_FPS, 30);

    return true;
}

void CameraModel::close()
{
    if (m_cap.isOpened())
        m_cap.release();
}

bool CameraModel::read(cv::Mat &frame)
{
    if (!m_cap.isOpened())
        return false;
    if (!m_cap.read(frame) || frame.empty())
        return false;
    return true;
}

bool CameraModel::isOpened() const
{
    return m_cap.isOpened();
}
