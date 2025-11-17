#ifndef CAMERAMODEL_H
#define CAMERAMODEL_H

#include <QObject>
#include <opencv2/opencv.hpp>


// Python 버전 CameraModel을 단순화한 C++ 버전
class CameraModel : public QObject
{
    Q_OBJECT
public:
    explicit CameraModel(QObject *parent = nullptr);

    // index: 0,1,... 웹캠 번호
    bool open(int index);
    void close();
    bool read(cv::Mat &frame);
    bool isOpened() const;

private:
    cv::VideoCapture m_cap;
};

#endif // CAMERAMODEL_H
