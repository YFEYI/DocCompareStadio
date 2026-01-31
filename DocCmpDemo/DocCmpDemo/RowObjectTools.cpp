#include "RowObjectTools.h"

RowObjectTools::RowObjectTools()
{
	reCJK = QRegularExpression(RE_CJK,
		QRegularExpression::UseUnicodePropertiesOption);

	reLatin = QRegularExpression(RE_LATIN);

	QRegularExpression reNumberUnit(
		RE_NUMBER_UNIT,
		QRegularExpression::CaseInsensitiveOption);

	reSymbolOnly = QRegularExpression(RE_SYMBOLS_ONLY);

	reControl = QRegularExpression(RE_CONTROL);

	reNoise = QRegularExpression(RE_NOISE);
}

RowObjectTools::~RowObjectTools()
{}

void RowObjectTools::makeRowVecFromOcrResult(QVector<RowObject>& docment, QStringList & ocrTexts, QVector<QRect>& ocrRects, QVector<float>& ocrScores,int count)
{
	for (int i = 0; i < count; ++i)
	{
		RowObject row;
		row.m_nID = i;
		row.m_nLogicID = i;
		row.m_nRawText = ocrTexts.at(i) + "\n";
		row.m_nBBox = ocrRects.at(i);
		row.m_nConfidence = ocrScores.at(i);
		row.m_bCleaned = false;

		row = cleanRow(row);
		docment.push_back(row);
	}
}

void RowObjectTools::splitLineIdAndContent(QVector<RowObject> &docment, QString strValue)
{
	QStringList newLines = strValue.split("\n");

	for (QString line : newLines)
	{
		//qDebug() << "line" << line;
		RowObject row;
		int pos = line.indexOf(" ");
		int lineid = line.left(pos).toInt();
		QString rowValue = line.mid(pos + 1).trimmed();

		row.m_nID = lineid;
		row.m_nLogicID = lineid;
		row.m_nRawText = rowValue;
		row.m_bCleaned = false;
		//qDebug() << "id:" << lineid << "text:" << rowValue;

		docment.push_back(row);
	}
}

void RowObjectTools::splitLineIdAndClean(QVector<RowObject>& docment, QString strValue)
{

	QStringList newLines = strValue.split("\n");

	for (QString line : newLines)
	{
		qDebug() << "line" << line;
		RowObject row;
		int pos = line.indexOf(" ");
		int lineid = line.left(pos).toInt();
		QString rowValue = line.mid(pos + 1).trimmed();

		//QString rowValue = line.mid(pos + 1) + "\n";

		row.m_nID = lineid;
		row.m_nLogicID = lineid;
		row.m_nRawText = rowValue;
		row.m_bCleaned = false;
		row.m_bDeleted = false;
		//row.m_bMerged = false;
		//row.m_bSplitted = true;
		qDebug() << "id:" << lineid << "text:" << rowValue;

		row = cleanRow(row);
		//row.display();
		docment.push_back(row);
	}
}

RowObject  RowObjectTools::cleanRow(const RowObject& row)
{
	RowObject out = row;              // 保留原行
	QString t = row.m_nRawText;       // 原文本

	// 1. Unicode 规范化（可使用 ICU 或 Qt NFKC/NFC）
	t = t.normalized(QString::NormalizationForm_C);
	// 2. 去控制符
	checkRegExp(reControl, QStringLiteral("去控制符"));
	//t.replace(reControl, " ");
	// 3. trim去掉头尾的空白
	/*if(m_nConf.enableTrim)
		t = t.trimmed();*/
	// 4. 压缩空白
	if (m_nConf.enableNormalizeSpaces)
	{
		QRegularExpression r1(QStringLiteral(R"([\p{Zs}\p{Zl}\p{Zp}]+)"));
		checkRegExp(r1, QStringLiteral("压缩空格"));
		t.replace(QRegularExpression(QStringLiteral(R"([\p{Zs}\p{Zl}\p{Zp}]+)")) , " ");//匹配特殊空白
		//t = t.simplified();
	}
	// 5.去除装饰符号（前后修饰符）
	if (m_nConf.enableStripSymbols)
		t = clear_stripSymbols(t);
	// 6. 数字误识别修复
	if (m_nConf.enableDigitFix)
	{
		// OCR 错误：O → 0
		QRegularExpression re0(QStringLiteral(R"((?<=\d)O(?=\d))"));
		checkRegExp(re0, QStringLiteral("O → 0"));
		t.replace(re0, "0");

		// OCR 错误：l → 1
		QRegularExpression re1(QStringLiteral(R"((?<=\d)l(?=\d))"));
		checkRegExp(re1, QStringLiteral("l → 1"));
		t.replace(re1, "1");
	}
	// 7.替换全角：=》:
	t.replace(QStringLiteral(u"："),QStringLiteral(":"));

	// 1. 空行判定
	if (t.isEmpty()) {
		out.m_bDeleted = true;
		out.m_nCleanText = "";
		out.m_hFlags["is_empty"] = true;
		out.m_nRowType = "Empty";
		return out;
	}

	// 2. 分割线判定 （呈现为 -------- || || | 等）
	if (reNoise.match(t).hasMatch()) {
		out.m_bDeleted = true;
		out.m_hFlags["is_noise"] = true;
		out.m_nRowType = "Noise";
		out.m_nCleanText = t;
		return out;
	}

	// 3. 短的全符号行判定 纯符号行（短） -> 噪声
	if (t.length() <= 8 && reSymbolOnly.match(t).hasMatch()) {
		out.m_bDeleted = true;
		out.m_nCleanText = t;
		out.m_hFlags["is_symbol_noise"] = true;
		out.m_nRowType = "Noise";
		return out;
	}

	// 4. 重复字符检测（乱码保护）
	if (m_nConf.enableRepeatedCharCheck) {
		double ratio = cleanMaxCharRepeatRatio(t);
		if (ratio >= m_nConf.repeatedCharThreshold) {
			out.m_bDeleted = true;
			out.m_hFlags["is_repeated_char"] = true;
			out.m_hFlags["repeat_ratio"] = ratio;
			out.m_nRowType = "Unknown";
			out.m_nCleanText = t;
			return out;
		}
	}

	// 8. tokens
	QStringList tokens = cleanExtractTokens(t);
	int tokenCount = tokens.size();
	out.m_nChineseCharSetNum = m_nChineseCount;
	out.m_nEnglishCharSetNum = m_nEnglishCount;
	out.m_nNumberCharSetNum = m_nNumberCount;

	// 7. 噪声检测
	double punctCount = 0;
	for (auto c : t) if (clean_isSymbol(c)) punctCount++;
	double punctRatio = punctCount / t.size();
	//double repeatRatio = maxCharRepeatRatio(rawText);

	if (tokenCount == 0) {
		out.m_bDeleted = true;
		out.m_hFlags["no_tokens"] = true;
		out.m_nRowType = "Unknown";
	}
	else if (punctRatio > NOISE_PUNCT_RATIO) {
		out.m_bDeleted = true;
		out.m_hFlags["punct_noise"] = true;
		out.m_nRowType = "Noise";
	}
	else {
		// 保留行
		out.m_bCleaned = true;
		out.m_nCleanText = t;
		out.m_nWordTokens = tokens;
		out.m_nCleanRowWordNum = t.length();

		// 短行候选
		if (tokenCount <= 2 && t.size() <= SHORT_LINE_LEN)
		{
			out.m_nRowType = "Short";
			out.m_hFlags["short_line"] = true;
		}

		if (out.m_nRowType.isEmpty())
		{
			double chineseRatio = (static_cast<double>(out.m_nChineseCharSetNum) / out.m_nCleanRowWordNum);
			double englishRatio = (static_cast<double>(out.m_nEnglishCharSetNum) / out.m_nCleanRowWordNum);
			double numberRatio = (static_cast<double>(out.m_nNumberCharSetNum) / out.m_nCleanRowWordNum);

			if (chineseRatio >= CHINESE_WORD_ROW_RATIO)
			{
				out.m_nRowType = "Chinese";
			}
			else if (englishRatio >= ENGLISH_WORD_ROW_RATIO)
			{
				out.m_nRowType = "English";
			}
			else if (numberRatio >= NUMBER_WORD_ROW_RATIO)
			{
				out.m_nRowType = "Number";
			}
			else {
				out.m_nRowType = "Unknown";
			}
		}
			
	}
	return out;
}

QStringList RowObjectTools::cleanExtractTokens(const QString & s)
{
	int chineseCharSet = 0;
	int englishCharSet = 0;
	int numberCharSet = 0;
	QStringList tokens;
	auto matchCJK = reCJK.globalMatch(s);
	//提取中文
	while (matchCJK.hasNext())
	{
		QString token = matchCJK.next().captured(0);
		chineseCharSet += token.size();
		tokens << token;
	}
		
	//提取英文
	auto matchLatin = reLatin.globalMatch(s);
	while (matchLatin.hasNext())
	{
		QString token = matchLatin.next().captured(0);
		englishCharSet += token.size();
		tokens << token;
	}

	//提取数字
	auto matchNum = reNumberUnit.globalMatch(s);
	while (matchNum.hasNext()) {
		QString token = matchNum.next().captured(0);
		numberCharSet += token.size();
		if (!tokens.contains(token))
			tokens << token;
	}

	m_nChineseCount = chineseCharSet;	//中文字符数
	m_nEnglishCount = englishCharSet;	//英文字符数
	m_nNumberCount = numberCharSet;		//数字字符数

	return tokens;
}

double RowObjectTools::cleanMaxCharRepeatRatio(const QString & s)
{
	QVector<uint> ucs = s.toUcs4();
	if (ucs.isEmpty()) return 0.0;

	QHash<uint, int> freq;
	for (uint cp : ucs)
		freq[cp]++;

	int maxFreq = 0;
	for (auto v : freq.values())
		maxFreq = qMax(maxFreq, v);

	return double(maxFreq) / double(ucs.size());
}

bool RowObjectTools::clean_isCJK(QChar c)
{
	uint u = c.unicode();
	//CJK Unified Ideographs	4E00–9FFF	最常见的汉字
	//CJK Unified Ideographs Extension A	3400–4DBF	较生僻汉字
	//CJK Unified Ideographs Extension B	20000–2A6DF	生僻字
	//CJK Compatibility Ideographs	F900–FAFF	兼容汉字
	return (
		(u >= 0x4E00 && u <= 0x9FFF) ||  // CJK Unified Ideographs
		(u >= 0x3400 && u <= 0x4DBF) ||  // CJK Extension A
		(u >= 0x20000 && u <= 0x2A6DF) ||  // CJK Extension B
		(u >= 0x2A700 && u <= 0x2B73F) ||  // CJK Extension C
		(u >= 0x2B740 && u <= 0x2B81F) ||  // CJK Extension D
		(u >= 0x2B820 && u <= 0x2CEAF) ||  // CJK Extension E
		(u >= 0xF900 && u <= 0xFAFF) ||  // Compatibility Ideographs
		(u >= 0x2F800 && u <= 0x2FA1F)     // Compatibility Supplement
		);
}

bool RowObjectTools::clean_isSymbol(QChar c)
{
	return !(c.isDigit() || c.isLetter() || clean_isCJK(c));
}

QString RowObjectTools::clear_stripSymbols(const QString & s)
{
	QString out = s;

	// 去除行首尾的修饰符号
	out.remove(QRegularExpression(QStringLiteral(uR"(^[•·\-\|\_]+)"), QRegularExpression::UseUnicodePropertiesOption));
	out.remove(QRegularExpression(QStringLiteral(uR"([•·\-\|\_]+$)"), QRegularExpression::UseUnicodePropertiesOption));

	// 去除全角/半角括号等配对符号的残留
	/*out.remove(QRegularExpression(R"(^[()\[\]（）【】]+)", QRegularExpression::UseUnicodePropertiesOption));
	out.remove(QRegularExpression(R"([()\[\]（）【】]+$)", QRegularExpression::UseUnicodePropertiesOption));*/
	//out = out.trimmed();
	return out;
}

bool RowObjectTools::checkRegExp(QRegularExpression & re, QString msg)
{
	if (!re.isValid()) {
		qDebug() << "re无效！错误：" << re.errorString() << "位置：" << msg;
		return false;
	}
	return true;
}

int RowObjectTools::collectionRowObject2Doc(QVector<RowObject>& document, QVector<RowObject>& rows)
{
	if (!document.isEmpty())
	{
		document.clear();
	}
	for (RowObject &row : rows)
	{
		document.append(row);
	}
	return document.size();
}

int RowObjectTools::collectionCleanRowObject2Doc(QVector<RowObject>& document, QVector<RowObject>& rows)
{
	if (!document.isEmpty())
	{
		document.clear();
	}
	for (RowObject &row : rows)
	{
		if (row.m_bDeleted == true)
		{
			continue;
		}
		document.append(row);
	}
	return document.size();
}
