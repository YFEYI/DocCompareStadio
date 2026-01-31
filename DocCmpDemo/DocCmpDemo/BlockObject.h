#pragma once

#include <QObject>
#include <QHash>
#include <QVariant>
#include "math.h"
#include "RowObject.h"

class BlockObject
{
public:
	int m_nID = -1;
	QStringList m_nType;				// block类型，如 "paragraph", "header", "table", ...
	QVector<RowObject> m_vRows;			// block包含的行（全部）
	QVector<RowObject> m_vBlock;		// block包含的行（清洗后）

	QString m_nMergedText;			// block合并后的文本
	QStringList m_nMergedTokens;	// block合并后的tokens
	QRectF m_nMergeBBox;				// 合并后整体块的位置信息
	double m_nAvgLength = 0.00f;
	double m_nStdLength = 0.00f;

	bool m_bDeleted = false;		// 此Block是否被丢弃（某些块全噪声）
	bool m_bMergeBlock = false;      // 此Block是否由多个row合并

	// 可扩展 metadata
	QHash<QString, QVariant> m_hMeta;	// 元信息（例如平均行高、行距、特征等）

public:
	BlockObject();
	~BlockObject();
	void addRow(const RowObject& row);
	void updateAvgLength(); 
	void updateStdLength();
	double calculateAvgLength(int newRowLength);
	double calculateStdLength(int newRowLength);
	QString toString();
	void display();
};
