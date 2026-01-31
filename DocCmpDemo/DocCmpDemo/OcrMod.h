#pragma once
#include <QObject>
typedef void(*OCRFinishedCallback)(int count, void* userData);

typedef void(*InitOCR)();
typedef void(*InferOCR)();
typedef void(*SetImageByPath)(QString path);
typedef void(*SetQImage)(QImage &qimg);


typedef QStringList(*GetTextResult)();
typedef QVector<QPair<QRect, QString>>(*GetPairResult)();
typedef QVector<float>(*GetConfidenceResult)();

typedef void(*SetCallBackPtr)(void* userData);
typedef void(*SetCallBackFunc)(OCRFinishedCallback callback);
class OcrMod
{
	
};

