#ifndef VIDEOANALYZER_H
#define VIDEOANALYZER_H

#include "protocolconfig.h"

// Python 버전의 VideoAnalyzer 를 위한 C++ 스켈레톤
class VideoAnalyzer
{
public:
    explicit VideoAnalyzer(const ProtocolConfig &cfg)
        : m_cfg(cfg)
    {}

    // TODO: cv::Mat 또는 QImage 를 받아서 수면 레벨 계산 로직 구현
    int calculateWaterLevelDummy() const
    {
        // 일단은 더미 값만 반환
        return 0;
    }

private:
    ProtocolConfig m_cfg;
};

#endif // VIDEOANALYZER_H
