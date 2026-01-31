#pragma once

#include <QObject>
#include <iostream>
#include "RowObject.h"
#include <QString>
#include <QStringList>
#include <QRegularExpression>

class RowObjectTools
{
public:
	struct Config {
		bool enableTrim = true;
		bool enableNormalizeSpaces = true;
		bool enableRemoveNoiseLines = true;
		bool enableStripSymbols = true;
		bool enableDigitFix = true;
		bool enableRepeatedCharCheck = false;
		double repeatedCharThreshold = 0.6;
	};
private:
	Config m_nConf;

	//至少保留 1 个有效 token（中文/拉丁/数字）
	int MIN_TOKEN_COUNT_KEEP = 1;	
	//若标点/符号占行字符 > 80% → 噪声
	double NOISE_PUNCT_RATIO = 0.8f;
	//同一字符占比超过 60 % → 噪声
	double REPEATED_CHAR_RATIO = 0.6f;
	//长度 ≤ 2 的行视为“短行”，需额外规则判断
	int SHORT_LINE_LEN = 2;
	//单字符若在允许列表则保留
	QStringList SINGLE_CHAR_ALLOWLIST = {QStringLiteral("°"), QStringLiteral("%"), QStringLiteral("®"),QStringLiteral("™")};
	//考虑合并的候选：邻接行合计 token 数 ≤ 5 时可以尝试合并
	int MERGE_WINDOW_MAX_TOKENS = 5;
	double CHINESE_WORD_ROW_RATIO = 0.75f;
	double ENGLISH_WORD_ROW_RATIO = 0.80f;
	double NUMBER_WORD_ROW_RATIO = 0.80f;

	QString RE_CJK = QStringLiteral(R"(\p{Han}+)");//匹配汉字
	QString RE_LATIN = R"([A-za-z0-9.\-]+)"; //匹配字母数字与 “. - ” 组成的 token
	QString RE_NUMBER_UNIT = R"(\d+([.,]\d+)?([xX×]\d+)?(mm|cm|kg|g|L|ml|mL|%|°C|℃|P|BAR)?)";//匹配带单位数字
	QString RE_SYMBOLS_ONLY = R"(^[\s\-\_\|\\\/\.\[\]\(\)\*\+\'\"`]+$)"; //判断整行是否由纯符号组成
	QString RE_CONTROL = R"([\x00-\x1F\x7F])"; //匹配不可显示的控制字符
	QString RE_NOISE = R"(^[\s\-_\\|•·\.]+$)";

	int m_nChineseCount;	//中文字符数
	int m_nEnglishCount;	//英文字符数
	int m_nNumberCount;		//数字字符数
			
	QRegularExpression reCJK;
	QRegularExpression reLatin;
	QRegularExpression reNumberUnit;
	QRegularExpression reSymbolOnly;
	QRegularExpression reControl;
	QRegularExpression reNoise;



public:
	RowObjectTools();
	~RowObjectTools();
	void makeRowVecFromOcrResult(QVector<RowObject> &docment, QStringList &ocrTexts, QVector<QRect> &ocrRects, QVector<float> &ocrScores, int count);
	void splitLineIdAndContent(QVector<RowObject> &docment, QString strValue);
	void splitLineIdAndClean(QVector<RowObject> &docment, QString strValue);
	RowObject cleanRow(const RowObject& row);
	QStringList cleanExtractTokens(const QString& s);
	double cleanMaxCharRepeatRatio(const QString& s);
	inline bool clean_isCJK(QChar c);
	inline bool clean_isSymbol(QChar c);
	QString clear_stripSymbols(const QString& s);
	// 检查 QRegularExpression
	bool checkRegExp(QRegularExpression & re, QString msg);
	// 整理 Row信息
	int collectionRowObject2Doc(QVector<RowObject> &document, QVector<RowObject> &rows);
	int collectionCleanRowObject2Doc(QVector<RowObject> &document, QVector<RowObject> &rows);
};
