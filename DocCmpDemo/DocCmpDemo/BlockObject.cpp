#include "BlockObject.h"

BlockObject::BlockObject()
{

}

BlockObject::~BlockObject()
{}

void BlockObject::addRow(const RowObject& row)
{
	m_vRows.append(row);
	m_nMergedText.append(row.m_nCleanText);
	m_nMergedTokens.append(row.m_nWordTokens);
	updateAvgLength();
	updateStdLength();
	if (m_vRows.size() > 1)
	{
		m_bMergeBlock = true;
	}
}

void BlockObject::updateAvgLength()
{
	int total = 0;
	for (int i = 0; i < m_vRows.size(); ++i)
	{
		total += m_vRows[i].m_nCleanText.length();
	}
	m_nAvgLength = total / m_vRows.size();
}

void BlockObject::updateStdLength()
{
	if (m_vRows.size() == 0)
	{
		//qDebug() << "block empty";
		return;
	}
	if (m_nAvgLength == 0.00f)
	{
		//qDebug() << "avg none";
		return;
	}
	double sum_sq = 0.0;
	for (int i = 0; i < m_vRows.size(); ++i)
	{
		sum_sq += (m_vRows[i].m_nCleanText.length() - m_nAvgLength)*(m_vRows[i].m_nCleanText.length() - m_nAvgLength);
	}
	m_nStdLength = sqrt(sum_sq / m_vRows.size());
}

double BlockObject::calculateAvgLength(int newRowLength)
{
	int total = 0;
	for (int i = 0; i < m_vRows.size(); ++i)
	{
		total += m_vRows[i].m_nCleanText.length();
	}
	total += newRowLength;
	return m_nAvgLength = total / (m_vRows.size()+1);
}

double BlockObject::calculateStdLength(int newRowLength)
{
	if (m_vRows.size() == 0)
	{
		//qDebug() << "block empty";
		return 999.99;
	}
	if (m_nAvgLength == 0.00f)
	{
		//qDebug() << "avg none";
		return 999.99;
	}
	double sum_sq = 0.0;
	for (int i = 0; i < m_vRows.size(); ++i)
	{
		sum_sq += (m_vRows[i].m_nCleanText.length() - m_nAvgLength)*(m_vRows[i].m_nCleanText.length() - m_nAvgLength);
	}
	sum_sq += (newRowLength - m_nAvgLength)*(newRowLength - m_nAvgLength);

	return m_nStdLength = sqrt(sum_sq / (m_vRows.size()+1));
}

//QString BlockObject::toString()
//{
//	QString out;
//	out += QString("Block #%1\n").arg(m_nID);
//	out += QString("Type:[");
//	for (QString type : m_nType)
//	{
//		out += type+", ";
//	}
//	out += QString("]\n");
//	out += QString("Deleted: %1\n").arg(m_bDeleted ? "true" : "false");
//	out += QString("Merged Block: %1\n").arg(m_bMergeBlock ? "true" : "false");
//	// 合并文本
//	out += QString("Merged Text: %1\n").arg(m_nMergedText);
//	// Tokens
//	out += "Merged Tokens: [";
//	for (int i = 0; i < m_nMergedTokens.size(); ++i) {
//		out += m_nMergedTokens[i];
//		if (i + 1 < m_nMergedTokens.size())
//			out += ", ";
//	}
//	out += "]\n";
//	// 行信息
//	out += QString("Rows Count: %1\n").arg(m_vRows.size());
//	for (int i = 0; i < m_vRows.size(); ++i) {
//		const RowObject& r = m_vRows[i];
//		out += QString("  Row[%1] ID=%2 Cleaned=%3 Deleted=%4 Text=\"%5\" TextCodec=\"%6\" \n")
//			.arg(i)
//			.arg(r.m_nID)
//			.arg(r.m_bCleaned)
//			.arg(r.m_bDeleted)
//			.arg(r.m_nCleanText)
//			.arg(QString::fromUtf8(r.m_nCleanText.toUtf8().toHex()));
//	}
//	out += QString("Row Avg Length: %1\n").arg(m_nAvgLength);
//	out += QString("Row Std Length: %1\n").arg(m_nStdLength);
//	// Meta 信息
//	out += "Meta:\n";
//	for (auto it = m_hMeta.begin(); it != m_hMeta.end(); ++it) {
//		out += QString("  %1 : %2\n").arg(it.key(), it.value().toString());
//	}
//	return out;
//}

QString BlockObject::toString()
{
	QString out;
	out += QString("Block #%1\n").arg(m_nID);;
	// 行信息
	out += QString("Rows Count: %1\n").arg(m_vRows.size());
	for (int i = 0; i < m_vRows.size(); ++i) {
		const RowObject& r = m_vRows[i];
		out += QString("  Row[%1] ID=%2 Text=\"%3\"\n")
			.arg(i)
			.arg(r.m_nID)
			.arg(r.m_nCleanText);
	}
	out += QString("Row Avg Length: %1\n").arg(m_nAvgLength);
	out += QString("Row Std Length: %1\n").arg(m_nStdLength);
	return out;
}

void BlockObject::display()
{
	qDebug().noquote() << toString();
}
