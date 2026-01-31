#pragma once

#include <QObject>
#include <iostream>
#include "RowObject.h"
#include "BlockObject.h"
#include <QDateTime>
//struct BBox {
//	float x, y;       // 左上角
//	float width, height;
//	float rotation;   // 旋转角度（弧度或度数）
//};

class DocumentObject
{
public:
	int m_nDocID = -1;
	QVector<RowObject> m_vRows;		 // 所有行
	QVector<BlockObject> m_vBlocks;	// 由行组成的语义块
	QVector<int> m_vRowToBlock;		// 行块对照表
	QString m_nPureText;			//原始文本
	QString m_nFinalText;				// 文档最终输出

	// 可扩展 metadata
	QHash<QString, QVariant> m_hMeta;	// 文档元信息（语言、来源、页信息等）

	bool m_bValid = true;

public:
	DocumentObject();
	~DocumentObject();
};
