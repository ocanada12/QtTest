#include "protocolconfig.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

bool ProtocolConfig::loadFromJson(const QString &filePath)
{
    QFile f(filePath);
    if (!f.exists())
        return false;
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject())
        return false;
    const auto obj = doc.object();

    step1Min = obj.value("step1_min").toInt(step1Min);
    step1Max = obj.value("step1_max").toInt(step1Max);
    step2Min = obj.value("step2_min").toInt(step2Min);
    step2Max = obj.value("step2_max").toInt(step2Max);

    moveThreshold   = obj.value("move_threshold").toInt(moveThreshold);
    moveDurationSec = obj.value("move_duration").toInt(moveDurationSec);
    stopThreshold   = obj.value("stop_threshold").toInt(stopThreshold);
    stopDurationSec = obj.value("stop_duration").toInt(stopDurationSec);

    roiWidth   = obj.value("roi_width").toInt(roiWidth);
    roiHeight  = obj.value("roi_height").toInt(roiHeight);
    roiOffsetX = obj.value("roi_offset_x").toInt(roiOffsetX);
    roiOffsetY = obj.value("roi_offset_y").toInt(roiOffsetY);

    return true;
}

bool ProtocolConfig::saveToJson(const QString &filePath) const
{
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QJsonObject obj;
    obj["step1_min"] = step1Min;
    obj["step1_max"] = step1Max;
    obj["step2_min"] = step2Min;
    obj["step2_max"] = step2Max;

    obj["move_threshold"] = moveThreshold;
    obj["move_duration"]  = moveDurationSec;
    obj["stop_threshold"] = stopThreshold;
    obj["stop_duration"]  = stopDurationSec;

    obj["roi_width"]   = roiWidth;
    obj["roi_height"]  = roiHeight;
    obj["roi_offset_x"] = roiOffsetX;
    obj["roi_offset_y"] = roiOffsetY;

    QJsonDocument doc(obj);
    f.write(doc.toJson(QJsonDocument::Indented));
    return true;
}
