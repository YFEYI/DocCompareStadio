#include "RowObject.h"

RowObject::RowObject()
{}

RowObject::~RowObject()
{}

QString RowObject::toString()
{
	QStringList out;

	out << "RowObject {";
	out << QString("  m_nID        = %1").arg(m_nID);
	out << QString("  m_rawText    = \"%1\"").arg(m_nRawText);
	out << QString("  m_confidence = %1").arg(m_nConfidence);

	out << QString("  m_logicID    = %1").arg(m_nLogicID);
	out << QString("  m_cleanText  = \"%1\"").arg(m_nCleanText);
	out << QString("  m_wordTokens = [%1]").arg(m_nWordTokens.join(", "));
	out << QString("  m_nChineseCharSetNum = \"%1\"").arg(m_nChineseCharSetNum);
	out << QString("  m_nEnglishCharSetNum = \"%1\"").arg(m_nEnglishCharSetNum);
	out << QString("  m_nNumberCharSetNum = \"%1\"").arg(m_nNumberCharSetNum);
	out << QString("  m_nCleanRowWordNum = \"%1\"").arg(m_nCleanRowWordNum);
	out << QString("  m_nRowType = \"%1\"").arg(m_nRowType);

	// QVector<QString>
	QStringList anchors;
	for (const auto& a : m_nAnchorTokens)
		anchors << a;
	out << QString("  m_anchorTokens = [%1]").arg(anchors.join(", "));

	out << QString("  m_bCleaned   = %1").arg(m_bCleaned);
	out << QString("  m_bDeleted   = %1").arg(m_bDeleted);
	//out << QString("  m_bMerged    = %1").arg(m_bMerged);
	//out << QString("  m_bSplitted  = %1").arg(m_bSplitted);

	// flags
	QStringList flagList;
	for (auto it = m_hFlags.constBegin(); it != m_hFlags.constEnd(); ++it)
		flagList << QString("%1=%2").arg(it.key()).arg(it.value().toString());
	out << QString("  flags        = {%1}").arg(flagList.join(", "));

	out << "}";

	return out.join("\n");
}

void RowObject::display()
{
	//qDebug().noquote() << toString();
}
