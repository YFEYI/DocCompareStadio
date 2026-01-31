#include "BlockObjectTools.h"

QVector<BlockObject> BlockObjectTools::buildBlocks(const QVector<RowObject>& rows)
{
	QVector<BlockObject> blocks;
	if (rows.isEmpty()) return blocks;
	BlockObject currentBlock;
	m_pCurrentBlock = &currentBlock;
	int blockCounter = 0;
	currentBlock.m_nID = blockCounter++; //0

	RowObject prevRow = rows[0];
	currentBlock.addRow(prevRow);

	for (int i = 1; i < rows.size(); ++i)
	{
		const RowObject& currRow = rows[i];
		// 如果 shouldMerge 返回 true，则加入当前 block
		QString type = shouldMergeBlock(prevRow, currRow).second;
		bool b_merge = shouldMergeBlock(prevRow, currRow).first;
		if (b_merge)
		{
			currentBlock.m_nType.append(type);
			currentBlock.addRow(currRow);
		}
		else
		{
			// 否则，保存当前 block 并新建 block
			currentBlock.m_nType.append(type);
			blocks.append(currentBlock);

			currentBlock = BlockObject();
			m_pCurrentBlock = &currentBlock; //更新m_pCurrentBlock指针的指向
			currentBlock.m_nID = blockCounter++;
			currentBlock.addRow(currRow);
		}
		prevRow = currRow; // 更新上一行
	}
	// 添加最后一个 block
	if (!currentBlock.m_vRows.isEmpty())
		blocks.append(currentBlock);

	m_pCurrentBlock = nullptr;	//重置m_pCurrentBlock指针
	return blocks;
}

void BlockObjectTools::buildBlocksAll(QVector<BlockObject>& docBlock, const QVector<RowObject>& rows)
{
	if (rows.isEmpty()) return;
	BlockObject currentBlock;
	int blockCounter = 0;
	currentBlock.m_nID = blockCounter++; //0

	RowObject row = rows[0];
	currentBlock.addRow(row);

	for (int i = 1; i < rows.size(); ++i)
	{
		const RowObject& currRow = rows[i];
		QString type = "Single";
		bool b_merge = true;
		if (b_merge)
		{
			currentBlock.m_nType.append(type);
			currentBlock.addRow(currRow);
		}
	}
	docBlock.append(currentBlock);
}

void BlockObjectTools::buildBlocks(QVector<BlockObject>& docBlock, const QVector<RowObject>& rows)
{
	if (rows.isEmpty()) return ;
	BlockObject currentBlock;
	m_pCurrentBlock = &currentBlock;
	int blockCounter = 0;
	currentBlock.m_nID = blockCounter++; //0

	RowObject prevRow = rows[0];
	currentBlock.addRow(prevRow);

	for (int i = 1; i < rows.size(); ++i)
	{
		const RowObject& currRow = rows[i];
		// 如果 shouldMerge 返回 true，则加入当前 block
		QString type = shouldMergeBlock(prevRow, currRow).second;
		bool b_merge = shouldMergeBlock(prevRow, currRow).first;
		if (b_merge)
		{
			currentBlock.m_nType.append(type);
			currentBlock.addRow(currRow);
		}
		else
		{
			// 否则，保存当前 block 并新建 block
			currentBlock.m_nType.append(type);
			docBlock.append(currentBlock);

			currentBlock = BlockObject();
			m_pCurrentBlock = &currentBlock; //更新m_pCurrentBlock指针的指向
			currentBlock.m_nID = blockCounter++;
			currentBlock.addRow(currRow);
		}
		prevRow = currRow; // 更新上一行
	}
	// 添加最后一个 block
	if (!currentBlock.m_vRows.isEmpty())
		docBlock.append(currentBlock);

	m_pCurrentBlock = nullptr;	//重置m_pCurrentBlock指针
}

bool BlockObjectTools::checkRegExp(QRegularExpression & re,QString msg)
{
	if (!re.isValid()) {
		qDebug() << "re无效！错误：" << re.errorString()<<"位置："<<msg;
		return false;
	}
	return true;
}

QPair<bool, QString> BlockObjectTools::shouldMergeBlock(const RowObject& prev, const RowObject& curr)
{
	QString type;
	// 1. 任一被标记删除就不合并
	if (prev.m_bDeleted || curr.m_bDeleted)
	{
		type = "return";
		return QPair<bool,QString>(false, type);
	}
		

	// 2. 列表规则优先（遇到 bullet 列表一定单独处理）
	if (isListMerge(prev, curr))
	{
		type = "ListItem";
		return QPair<bool, QString>(true, type);
	}
		

	// 3. 标签–值合并
	if (isLabelMerge(prev, curr))
	{
		type = "Label";
		return QPair<bool, QString>(true, type);
	}
		
	// 4. 句子延续
	if (isSentenceContinuation(prev, curr))
	{
		type = "Paragraph";
		return QPair<bool, QString>(true, type);
	}
		
	// 5. 短行自然段落的合并
	if (isShortLineContinuation(prev, curr))
	{
		type = "ShortItem";
		return QPair<bool, QString>(false, type);
	}

	// 如果 curr 是标题 => 强制断块
	if (isEnglishTitle(curr.m_nCleanText))
	{
		type = "Title";
		return QPair<bool, QString>(false, type);
	}
		
	// 如果 prev 是标题 => 下方段落不与标题合并
	if (isEnglishTitle(prev.m_nCleanText))
	{
		type = "Title";
		return QPair<bool, QString>(false, type);
	}
		
	// 默认不合并
	type = "return";
	return QPair<bool, QString>(false, type);
}

bool BlockObjectTools::isLabelMerge(const RowObject & prev, const RowObject & curr)
{
	QString a = prev.m_nCleanText;
	QString b = curr.m_nCleanText;
	if (a.isEmpty() || b.isEmpty()) return false;

	// 1. 行尾是冒号
	QRegularExpression reLabel(R"(:|：$)");
	checkRegExp(reLabel, "reLabel");
	if (!a.endsWith(":") && !a.endsWith("："))
		return false;
	// 2. 下一行不能是噪声
	if (curr.m_bDeleted) return false;
	// 3. 下一行不能是 “•” 等 bullet
	if (b.startsWith("•") || b.startsWith("-"))
		return false;

	return true;
}

bool BlockObjectTools::isEnglishTitle(const QString& text)
{
	if (text.trimmed().isEmpty()) return false;

	QString t = text.trimmed();

	// -------- 1. 不以句号结尾(但可以以冒号结尾)
	if (t.endsWith(".")) return false;

	// -------- 2. 分词
	QStringList words = t.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
	
	if (words.size() < 3) return false;

	int upperCount = 0;
	int titleCaseCount = 0;

	for (const QString& w : words)
	{
		if (w.length() == 0) continue;

		QString u = w.toUpper();
		QString tCase = w.left(1).toUpper() + w.mid(1).toLower();

		if (w == u)
			upperCount++;
		if (w == tCase)
			titleCaseCount++;
	}

	// -------- 3. Title Case（大部分单词首字母大写）
	if (titleCaseCount >= words.size() - 1)
		return true;

	// -------- 4. 全大写（允许数字/符号）
	if (upperCount == words.size())
		return true;

	return false;
}

double BlockObjectTools::computeBlockSimilarity(BlockObject & block1, BlockObject & block2)
{
	// ============= 0. 空 block 校验 =============
	if (block1.m_bDeleted || block2.m_bDeleted)
	{
		return 0.0;
	}
	if (block1.m_nMergedText.isEmpty() || block2.m_nMergedText.isEmpty())
	{
		return 0.0;
	}
	// ============= 1. Token 相似度 =============
	double tokenSim = 0.0f;
	std::string tokenString1 = block1.m_nMergedTokens.join(" ").toStdString();
	std::string tokenString2 = block2.m_nMergedTokens.join(" ").toStdString();
	tokenSim = rapidfuzz::fuzz::token_sort_ratio(tokenString1, tokenString2) / 100.0;

	// ============= 2. Anchor 相似度 =============
	/*QSet<QString> setA = QSet<QString>(block1.m_hMeta["anchors"].toStringList().begin(),
		A.m_hMeta["anchors"].toStringList().end());
	QSet<QString> setB = QSet<QString>(block1.m_hMeta["anchors"].toStringList().begin(),
		B.m_hMeta["anchors"].toStringList().end());*/

	/*int shared = setA.intersect(setB).size();
	int total = std::max(setA.size(), setB.size());
	double anchorSim = (total == 0 ? 0.0 : (double)shared / total);
	return 0.0;*/

	// ============= 2. 文本Length 相似度 =============
	int lenA = block1.m_nMergedText.length();
	int lenB = block2.m_nMergedText.length();
	double lengthSim = 1.0 - (double)abs(lenA - lenB) / std::max(lenA, lenB);

	// ============= 3.文本整体 相似度 ================
	double textSim = 0.0f;
	std::string rowMergeString1 = block1.m_nMergedText.toUtf8().toStdString();
	std::string rowMergeString2 = block2.m_nMergedText.toUtf8().toStdString();
	textSim = rapidfuzz::fuzz::ratio(rowMergeString1, rowMergeString2) / 100.0;

	// ============= 4. 行数量结构相似度 =============
	int rowsA = block1.m_vRows.size();
	int rowsB = block2.m_vRows.size();
	double rowSim = 1.0 - (double)abs(rowsA - rowsB) / std::max(rowsA, rowsB);

	// ============= 5. Type bonus =============
	double typeBonus = 0.0;
	/*if (block1.m_nType == block1.m_nType)
		typeBonus = 1.0;
	else
		typeBonus = 0.8;*/

	// ============= 6. 综合评分 =============
	double w_token = 6;
	double w_text = 2.5;
	double w_len = 0.5;
	//const double w_anchor = 0.15;
	const double w_row = 0.5;
	const double w_type = 0.5;

	double score =
		w_token * tokenSim
		+ w_len * lengthSim
		+ w_text * textSim
		+ w_row * rowSim
		+ w_type * typeBonus;
	//return clampSim(score, 0.0, 1.0);
	return softSigmoid(score);
}

void BlockObjectTools::computeBlockCharDiff(BlockObject & block1, BlockObject & block2)
{
	std::wstring str1 = q2w(block1.m_nMergedText);
	std::wstring str2 = q2w(block2.m_nMergedText);
	diffs = dmp.diff_main(str1, str2);
	dmp.diff_cleanupSemantic(diffs);

	// 3) 遍历 diffs，看结果
	for (const auto& d : diffs) {
		switch (d.operation) {
		case diff_match_patch<std::string>::Operation::EQUAL:
			qDebug() << QString("EQUAL: ") << QString::fromStdWString(d.text) << "\n";
			break;
		case diff_match_patch<std::string>::Operation::INSERT:
			qDebug() << QString("INSERT: ") << QString::fromStdWString(d.text) << "\n";
			break;
		case diff_match_patch<std::string>::Operation::DELETE:
			qDebug() << QString("DELETE: ") << QString::fromStdWString(d.text) << "\n";
			break;
		}
	}
}

BlockDiffResult BlockObjectTools::computeBlockCharDiffResult(BlockObject & block1, BlockObject & block2)
{
	std::wstring wstr1 = q2w(block1.m_nMergedText);
	std::wstring wstr2 = q2w(block2.m_nMergedText);
	diffs = dmp.diff_main(wstr1, wstr2);
	dmp.diff_cleanupSemantic(diffs);

	// 3) 重新封装Diff结果用于显示
	int countA = 0;
	int countB = 0;
	std::wstring empty = L"";
	BlockDiffResult diffBlock;
	for (const auto& d : diffs) {
		DiffObject diffObj;
		switch (d.operation) {
		case diff_match_patch<std::string>::Operation::EQUAL:
			diffObj.op = DiffObject::Equal;
			diffObj.textA = w2q(d.text);
			diffObj.textB = w2q(d.text);
			diffObj.lenA = diffObj.textA.size();
			diffObj.lenB = diffObj.textB.size();
			diffObj.startA = countA;
			diffObj.startB = countB;
			countA += diffObj.lenA;
			countB += diffObj.lenB;
			break;
		case diff_match_patch<std::string>::Operation::INSERT:
			diffObj.op = DiffObject::Insert;
			diffObj.textA = w2q(empty);
			diffObj.textB = w2q(d.text);
			diffObj.lenA = diffObj.textA.size();
			diffObj.lenB = diffObj.textB.size();
			diffObj.startA = countA;
			diffObj.startB = countB;
			countA += diffObj.lenA;
			countB += diffObj.lenB;
			break;
		case diff_match_patch<std::string>::Operation::DELETE:
			diffObj.op = DiffObject::Delete;
			diffObj.textA = w2q(d.text);
			diffObj.textB = w2q(empty);
			diffObj.lenA = diffObj.textA.size();
			diffObj.lenB = diffObj.textB.size();
			diffObj.startA = countA;
			diffObj.startB = countB;
			countA += diffObj.lenA;
			countB += diffObj.lenB;
			break;
		}
		diffBlock.segments.append(diffObj);
	}
	diffBlock.blockA_ID = block1.m_nID;
	diffBlock.blockB_ID = block2.m_nID;
	diffBlock.mergedTextA = block1.m_nMergedText;
	diffBlock.mergedTextB = block2.m_nMergedText;
	return diffBlock;
}

int BlockObjectTools::mergeBlockDiffResult(BlockDiffResult& blockDiffResult)
{
	const QVector<DiffObject> tempSegments = blockDiffResult.segments;
	const int segmentSize = tempSegments.size();

	blockDiffResult.segments.clear();
	if (segmentSize == 0) return 0;

	int count = 0;

	while (count < segmentSize - 1)
	{
		const DiffObject& prev = tempSegments[count];
		const DiffObject& curr = tempSegments[count + 1];

		// Delete + Insert
		if (prev.op == DiffObject::Delete && curr.op == DiffObject::Insert)
		{
			DiffObject obj;
			obj.op = DiffObject::Replace;

			obj.textA = prev.textA;
			obj.textB = curr.textB;

			obj.startA = prev.startA;
			obj.startB = curr.startB;

			obj.lenA = prev.lenA;
			obj.lenB = curr.lenB;

			blockDiffResult.segments.push_back(obj);
			count += 2;
			continue;
		}

		// Insert + Delete
		if (prev.op == DiffObject::Insert && curr.op == DiffObject::Delete)
		{
			DiffObject obj;
			obj.op = DiffObject::Replace;

			obj.textA = curr.textA;
			obj.textB = prev.textB;

			obj.startA = curr.startA;
			obj.startB = prev.startB;

			obj.lenA = curr.lenA;
			obj.lenB = prev.lenB;

			blockDiffResult.segments.push_back(obj);
			count += 2;
			continue;
		}

		blockDiffResult.segments.push_back(prev);
		count++;
	}

	// 补最后一个
	if (count == segmentSize - 1)
	{
		blockDiffResult.segments.push_back(tempSegments[count]);
	}

	return blockDiffResult.segments.size();
}

inline double BlockObjectTools::softSigmoid(double x)
{
	return 1.0 / (1.0 + std::exp(-x));
}

std::string BlockObjectTools::toUtf8(QString & s)
{
	QByteArray ba = s.toUtf8();
	return std::string(ba.constData(), ba.length());
}

QString BlockObjectTools::fromUtf8(const std::string& s) {
	return QString::fromUtf8(s.data(), s.size());
}

std::wstring BlockObjectTools::q2w(const QString & s)
{
	return std::wstring(reinterpret_cast<const wchar_t*>(s.utf16()));
}

QString BlockObjectTools::w2q(const std::wstring & ws)
{
	return QString::fromWCharArray(ws.c_str());
}

bool BlockObjectTools::isListItem(const RowObject & row)
{
	QString t = row.m_nCleanText;

	QRegularExpression reBullet(QStringLiteral(R"(^(\s*[•\-·\*o●]|^\d+\.)\s+)"));
	checkRegExp(reBullet, "reBullet");
	return reBullet.match(t).hasMatch();
}

bool BlockObjectTools::isListMerge(const RowObject & prev, const RowObject & curr)
{
	return isListItem(prev) && isListItem(curr);
}

bool BlockObjectTools::isSentenceContinuation(const RowObject & prev, const RowObject & curr)
{
	QString a = prev.m_nCleanText.trimmed();
	QString b = curr.m_nCleanText.trimmed();

	if (a.isEmpty() || b.isEmpty())
		return false;

	// 1) 下行不能是噪声
	if (curr.m_bDeleted)
		return false;

	// 2) 安全增强：a 很短（例如 <4 字）则不合并（可能是噪声）
	if (a.length() < 4)
		return false;

	// 3) 上行必须以延续符号结尾，下行必须以正常字符开头
	QRegularExpression reEndContinue(QStringLiteral(uR"([,，、;；。．\.！？?!…\-—/（(]$)"));
	QRegularExpression reStartText(QStringLiteral(uR"(^[\p{L}\p{N}\x{4E00}-\x{9FFF}].*)"),
		QRegularExpression::UseUnicodePropertiesOption);
	checkRegExp(reEndContinue, "reEndContinue");
	checkRegExp(reStartText, "reStartText");
	if (reEndContinue.match(a).hasMatch() && reStartText.match(b).hasMatch())
		return true;

	// 4) 上行必须以正常字符结尾，下行必须以文本常用符号开头
	QRegularExpression reEndText(QStringLiteral(uR"([\p{L}\p{N}\x{4E00}-\x{9FFF}]$)"));
	QRegularExpression reStartSymbol(QStringLiteral(uR"(^[,，、;；。．\.！？?!…\-—/（(].*)"),
		QRegularExpression::UseUnicodePropertiesOption);
	checkRegExp(reEndText, "reEndText");
	checkRegExp(reStartSymbol, "reStartSymbol");
	if (reEndText.match(a).hasMatch() && reStartSymbol.match(b).hasMatch())
		return true;

	// 4) 上行必须以正常字符结尾，下行以正常字符开头并以终结字符结尾则合并
	QRegularExpression reEndTrimmed(QStringLiteral(uR"(^[;；。．\.！？?!）)].*)"),
		QRegularExpression::UseUnicodePropertiesOption);
	checkRegExp(reEndTrimmed, "reEndTrimmed");
	if (reEndText.match(a).hasMatch() && reStartText.match(b).hasMatch() && reEndTrimmed.match(b).hasMatch())
		return true;

	//如果block已经有大于等于两行
	if (m_pCurrentBlock->m_vRows.size() >= 2 && a.length() > 8 && b.length() > 8)
	{
		double newAvgLength = m_pCurrentBlock->calculateAvgLength(b.length());
		double newStdLength = m_pCurrentBlock->calculateStdLength(b.length());
		bool avgRange = 
			abs(m_pCurrentBlock->m_nAvgLength - newAvgLength) / m_pCurrentBlock->m_nAvgLength  <= conf.AVG_DIFF_THRESHOLD; //0.1
		bool stdRange = 
			abs(m_pCurrentBlock->m_nStdLength - newStdLength) / m_pCurrentBlock->m_nStdLength <= conf.STD_DIFF_THRESHOLD; //0.1
		
		if (avgRange || stdRange)
		{
			return true;
		}
	}
	return false;
}


bool BlockObjectTools::isShortLineContinuation(const RowObject & prev, const RowObject & curr)
{
	QString a = prev.m_nCleanText;
	QString b = curr.m_nCleanText;
	// 1. 两行都很短
	if (a.length() > 4 || b.length() > 4)
		return false;
	// 2. 不以句号/问号/叹号 结束
	QRegularExpression reEnd(QStringLiteral(R"([。．\.！？?!]$)"));
	checkRegExp(reEnd, "reEnd");
	if (reEnd.match(a).hasMatch())
		return false;
	// 3. 下一行为句子的自然延续（字母/数字/汉字开头）
	QRegularExpression reStart(R"(^[\p{L}\p{N}\x{4E00}-\x{9FFF}].*)");
	checkRegExp(reStart, "reStart");
	if (!reStart.match(b).hasMatch())
		return false;
	return true;
}


