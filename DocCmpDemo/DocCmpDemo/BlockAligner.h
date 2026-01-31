#pragma once
#include <QVector>
#include <QPair>
#include <QDebug>
#include <algorithm>
#include <cmath>
#include "BlockObject.h"
#include "BlockObjectTools.h"

class BlockAligner
{
public:
	QVector<QPair<int, int>> m_nBlockResult;
	bool debugMatrix = false;
	QVector<QVector<double>> m_martrixDp;
	QVector<QVector<int>> m_martrixPath;
	QVector<QVector<double>> m_martrixSim;

public:
	BlockAligner();

	// 主入口：对齐两个文档的 block 序列
	QVector<QPair<int, int>> alignBlocks(QVector<BlockObject>& A,
		QVector<BlockObject>& B);

	void saveBlockPair(QVector<QPair<int, int>> pair);
	void saveDpPathMatrix(QVector<QVector<double>> m1, QVector<QVector<int>> m2);
	void saveDpPathMatrix(QVector<QVector<double>> m1, QVector<QVector<int>> m2, QVector<QVector<double>> m3);

	void clearAlignerHistory();

private:
	QPair<double, double> computeFinalSim(int i, int j,
		QVector<BlockObject>& A,
		QVector<BlockObject>& B);
	template <typename T>
	inline T clampSim(T v, T lo, T hi);
	inline double softSigmoid(double x);

private:
	double m_maxJump = 8;     // 最大跳跃距离（防止 1→10）
	double m_lambda = 0.15;  // 位置惩罚系数
	double m_gamma = 0.05;  // 临近偏置
	double m_gapPenalty = -0.25; // 跳过一个 block 的代价
};

template<typename T>
inline T BlockAligner::clampSim(T v, T lo, T hi)
{
	return std::max(lo, std::min(v, hi));
}
