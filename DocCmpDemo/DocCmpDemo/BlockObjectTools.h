#pragma once
#include <iostream>
#include <QVector>
#include <QRegularExpression>
#include <algorithm>
#include "rapidfuzz/fuzz.hpp"
#include "BlockObject.h"
#ifdef DELETE
#undef DELETE
#endif

#include "diff_match_patch.h"
#include "BlockDiffResult.h"

class BlockObjectTools
{
private:
	struct Config {
		double AVG_DIFF_THRESHOLD = 0.05;
		double STD_DIFF_THRESHOLD = 0.1;
	};
	diff_match_patch<std::wstring> dmp;
	diff_match_patch<std::wstring>::Diffs diffs;
	
public:
	BlockObject *m_pCurrentBlock = nullptr;
	Config conf;
public:
	// 从 Row 列表构建 Block 列表
	QVector<BlockObject> buildBlocks(const QVector<RowObject>& rows);
	void buildBlocks(QVector<BlockObject> &docBlock, const QVector<RowObject>& rows);
	void buildBlocksAll(QVector<BlockObject> &docBlock, const QVector<RowObject>& rows);

	// 检查 QRegularExpression
	bool checkRegExp(QRegularExpression & re, QString msg);

	//
	QPair<bool, QString> shouldMergeBlock(const RowObject& prev, const RowObject& curr);
	bool isListItem(const RowObject& row);
	bool isListMerge(const RowObject& row, const RowObject& curr);
	bool isLabelMerge(const RowObject& pre, const RowObject& curr);
	bool isSentenceContinuation(const RowObject& prev, const RowObject& curr);
	bool isShortLineContinuation(const RowObject& prev, const RowObject& curr);
	bool isEnglishTitle(const QString& text);

	//计算相似度
	double computeBlockSimilarity(BlockObject& block1, BlockObject &block2);
	//计算Block的Diff
	void computeBlockCharDiff(BlockObject &block1, BlockObject &block2);
	BlockDiffResult computeBlockCharDiffResult(BlockObject &block1, BlockObject &block2);
	int mergeBlockDiffResult(BlockDiffResult &blockDiffResult);
private:
	template <typename T>
	inline T clampSim(T v, T lo, T hi);
	inline double softSigmoid(double x);
	std::string toUtf8(QString& s);
	QString fromUtf8(const std::string& s);
	std::wstring q2w(const QString& s);
	QString w2q(const std::wstring& ws);
};

template<typename T>
inline T BlockObjectTools::clampSim(T v, T lo, T hi)
{
	return std::max(lo, std::min(v, hi));
}
