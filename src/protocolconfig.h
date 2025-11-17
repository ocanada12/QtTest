#ifndef PROTOCOLCONFIG_H
#define PROTOCOLCONFIG_H

#include <QString>

class ProtocolConfig
{
public:
    // Progress bar 구간
    int step1Min = 100;
    int step1Max = 200;
    int step2Min = 100;
    int step2Max = 200;

    // 자동 동작 조건 (예시 값)
    int moveThreshold = 200;
    int moveDurationSec = 10;
    int stopThreshold = 300;
    int stopDurationSec = 10;

    // ROI 설정
    int roiWidth = 100;
    int roiHeight = 100;
    int roiOffsetX = 0;
    int roiOffsetY = 0;

    bool loadFromJson(const QString &filePath);
    bool saveToJson(const QString &filePath) const;
};

#endif // PROTOCOLCONFIG_H
