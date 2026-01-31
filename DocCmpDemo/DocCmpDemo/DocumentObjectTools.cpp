#include "DocumentObjectTools.h"

BlockAligner DocumentObjectTools::makeDocumentAligner(DocumentObject doc1, DocumentObject doc2)
{
	BlockAligner alignerTools;
	alignerTools.alignBlocks(doc1.m_vBlocks, doc2.m_vBlocks);
	if (alignerTools.m_nBlockResult.size() != 0)
	{
		QString alignerResult = QString("AlignerResult:[");
		for (QPair<int, int> p : alignerTools.m_nBlockResult)
		{
			alignerResult += QString("{%1, %2},").arg(p.first).arg(p.second);
		}
		alignerResult += QString("]");
		qDebug() << alignerResult;
	}
	return alignerTools;
}

QVector<BlockDiffResult> DocumentObjectTools::makeDocumentDiffs(DocumentObject doc1, DocumentObject doc2, BlockAligner &aligner)
{
	QVector<QPair<int, int>> vBlockPair = aligner.m_nBlockResult;
	QVector<BlockDiffResult> blockDiffResults;
	BlockObjectTools tools;
	for (QPair<int, int> p : vBlockPair)
	{
		if (p.first != -1 && p.second != -1)
		{
			qDebug() << QString("block{%1} <==> block{%2}")
				.arg(p.first).arg(p.second);
			BlockDiffResult rs = tools.computeBlockCharDiffResult(
				doc1.m_vBlocks[p.first], doc2.m_vBlocks[p.second]);
			int i = tools.mergeBlockDiffResult(rs);
			qDebug()<<QStringLiteral("Replace Merge size: %1").arg(i);
			blockDiffResults.append(rs);
		}
		if (p.first != -1 && p.second == -1)
		{
			qDebug() << QString("block{%1} <==> delete").arg(p.first);
			BlockDiffResult rs;
			rs.blockA_ID = p.first;
			rs.blockB_ID = p.second;
			rs.mergedTextA = doc1.m_vBlocks[p.first].m_nMergedText;
			rs.mergedTextB = "";
			blockDiffResults.append(rs);
		}
		if (p.first == -1 && p.second != -1)
		{
			qDebug() << QString("insert <==> block{%1}").arg(p.second);
			BlockDiffResult rs;
			rs.blockA_ID = p.first;
			rs.blockB_ID = p.second;
			rs.mergedTextA = "";
			rs.mergedTextB = doc2.m_vBlocks[p.second].m_nMergedText;
			blockDiffResults.append(rs);
		}
	}
	return blockDiffResults;
}



double** DocumentObjectTools::makeSimMatrixBlock(DocumentObject doc1, DocumentObject doc2)
{
	double** matrix;
	int b1 = doc1.m_vBlocks.size();
	int b2 = doc2.m_vBlocks.size();
	matrix = new double*[b1];
	for (int i = 0; i < b1; ++i)
	{
		matrix[i] = new double[b2];
		// 初始化，避免出现随机垃圾值
		std::fill(matrix[i], matrix[i] + b2, 0.0);
	}
	return matrix;
}

void DocumentObjectTools::freeMatrix(double ** matrix, int b1)
{
	for (int i = 0; i < b1; ++i)
	{
		delete[] matrix[i];
	}
	delete[] matrix;
}

