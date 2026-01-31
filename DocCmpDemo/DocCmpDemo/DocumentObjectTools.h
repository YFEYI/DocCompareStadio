#pragma once
#include <iostream>
#include "DocumentObject.h"
#include "BlockAligner.h"
//#include "BlockDiffResult.h"
#include "diff_match_patch.h"
class DocumentObjectTools
{
private:
	double** m_nSimMatrix;
	diff_match_patch<std::string> dmp;
public:
	BlockAligner makeDocumentAligner(DocumentObject doc1, DocumentObject doc2);
	QVector<BlockDiffResult> makeDocumentDiffs(DocumentObject doc1, DocumentObject doc2, BlockAligner &aligner);
private:
	//void makeDocumentAligner(DocumentObject doc1, DocumentObject doc2);
	double** makeSimMatrixBlock(DocumentObject doc1, DocumentObject doc2);
	void freeMatrix(double** matrix, int b1);
};
