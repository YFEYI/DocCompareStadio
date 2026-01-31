#pragma once
#include <QObject>
#include "DiffObject.h"
class BlockDiffResult
{
public:
	int blockA_ID;   // 原稿 block id
	int blockB_ID;   // 设计稿 block id
	QVector<DiffObject> segments;  // 专供 UI 使用

	QString mergedTextA;  // 原稿合并文本
	QString mergedTextB;  // 设计稿合并文本
};

