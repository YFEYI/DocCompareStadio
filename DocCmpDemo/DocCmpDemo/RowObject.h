#pragma once

#include <QString>
#include <QVector>
#include <QDebug>
#include <QRectF>
class RowObject
{
public:
	RowObject();
	~RowObject();
	QString toString();
	void display();

public:
	// ================================
    // 1) 基础属性（来自OCR）
    // ================================
	int m_nID = -1;					// 原生行号 ID（OCR行序）
	QString m_nRawText;				// 原始文本
	float m_nConfidence  = -1.0f;       // 行平均置信度 (0.0~1.0)
	QRectF m_nBBox;						// 行位置 + 方向（可扩展）

	// ================================
	// 2) 清理后的逻辑数据
	// ================================
	int m_nLogicID = -1;			// 清洗、重排后的顺序 ID
	QString m_nCleanText;			// 清理后的文本 (去噪/正则/纠错)
	int m_nChineseCharSetNum=0;		//中文字符数
	int m_nEnglishCharSetNum=0;		//英文字符数
	int m_nNumberCharSetNum=0;		//数字字符数
	int m_nCleanRowWordNum=0;			//总字符数
	QString m_nRowType = "";

	// ================================
	// 3) 分词,关键词,锚点
	// ================================
	QStringList m_nWordTokens;  // 分词 Token（用于相似度对齐）
	QStringList m_nAnchorTokens; // 锚点 Token（用于相似度对齐）
	
	// ================================
	// 4) 行状态标记
	// ================================
	bool m_bCleaned = false;          // 是否执行了清洗流程(可恢复)
	bool m_bDeleted = false;          // 是否逻辑删除(保留原始数据)

	// ================================
	// 5) 扩展配置
	// ================================
	QHash<QString, QVariant> m_hFlags;
};
