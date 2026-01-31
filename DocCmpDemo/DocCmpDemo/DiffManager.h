#pragma once
#include <QObject>
#include "RowObject.h"
#include "RowObjectTools.h"
#include "BlockObjectTools.h"
#include "DocumentObjectTools.h"
class DiffManager
{
public:
	static RowObjectTools getRowtools();
	static BlockObjectTools getBlocktools();
	static DocumentObjectTools getDocumenttools();
private:
	QVector<RowObject> m_vDocRowA;
	QVector<RowObject> m_vDocRowB;
};

