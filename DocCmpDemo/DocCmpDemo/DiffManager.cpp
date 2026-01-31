#include "DiffManager.h"

RowObjectTools DiffManager::getRowtools()
{
	static RowObjectTools m_rowTools;
	return m_rowTools;
}

BlockObjectTools DiffManager::getBlocktools()
{
	static BlockObjectTools m_blockTools;
	return m_blockTools;
}

DocumentObjectTools DiffManager::getDocumenttools()
{
	static DocumentObjectTools m_documentTools;
	return m_documentTools;
}
