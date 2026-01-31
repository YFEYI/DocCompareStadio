#include "BlockAligner.h"

BlockAligner::BlockAligner()
{
}

QVector<QPair<int, int>> BlockAligner::alignBlocks(QVector<BlockObject>& A, QVector<BlockObject>& B)
{
	int N = A.size();
	int M = B.size();
	//qDebug() << "N:" << N << "M" << M;

	QVector<QVector<double>> dp(N + 1, QVector<double>(M + 1, -1e99));
	QVector<QVector<int>> path(N + 1, QVector<int>(M + 1, 0));
	QVector<QVector<double>> sim(N, QVector<double>(M, 0));

	dp[0][0] = 0.0;
	
	for (int i = 1; i <= N; ++i)
	{
		dp[i][0] = dp[i-1][0] + m_gapPenalty;
		path[i][0] = 1;	// 来自上方（删除行为）
	}
	for (int j = 1; j <= M; ++j)
	{
		dp[0][j] = dp[0][j - 1] + m_gapPenalty;
		path[0][j] = 2; // 来自左方（插入行为）
	}

	// =======================
	//    DP 填表
	// =======================
	for (int i = 1; i <= N; ++i)
	{
		for (int j = 1; j <= M; ++j)
		{
			QPair<double, double> finalSim = computeFinalSim(i - 1, j - 1, A, B);
			sim[i - 1][j - 1] = finalSim.first;
			double scoreAlign = finalSim.second + dp[i - 1][j - 1];
			//qDebug() << QString("{%1, %2}:%3").arg(i - 1).arg(j - 1).arg(finalSim.first);
			double scoreDelete = dp[i - 1][j] + m_gapPenalty;
			double scoreInsert = dp[i][j - 1] + m_gapPenalty;
			double best = scoreAlign;
			int direction = 3; //左上

			if (scoreDelete > best) {
				best = scoreDelete;
				direction = 1; // from i-1,j
			}
			if (scoreInsert > best) {
				best = scoreInsert;
				direction = 2; // from i,j-1
			}
			dp[i][j] = best;
			path[i][j] = direction;
		}
	}

	// =======================
	//    回溯路径
	// =======================
	int i = N;
	int j = M;

	while (i > 0 || j > 0)
	{
		int p = path[i][j]; //右下角
		if (p == 3)
		{
			m_nBlockResult.push_back({ i - 1,j - 1 });
			i--;
			j--;
		}
		else if (p == 1)
		{
			// delete（跳过 A[i-1]）
			m_nBlockResult.push_back({ i - 1, -1 });
			i--;
		}
		else if (p == 2) {
			// insert（跳过 B[j-1]）
			m_nBlockResult.push_back({ -1, j - 1 });
			j--;
		}
	}
	std::reverse(m_nBlockResult.begin(), m_nBlockResult.end());
	//saveDpPathMatrix(dp, path);
	saveDpPathMatrix(dp, path, sim);
	return m_nBlockResult;
}

void BlockAligner::saveBlockPair(QVector<QPair<int, int>> pair)
{
	if (m_nBlockResult.size() != 0)
	{
		return;
	}
	for (QPair<int, int> p : pair)
	{
		m_nBlockResult.push_back({ p.first,p.second });
	}
}

void BlockAligner::saveDpPathMatrix(QVector<QVector<double>> m1, QVector<QVector<int>> m2)
{
	int x_dp = 0, y_dp = 0;
	if (!m1.isEmpty())
	{
		x_dp = m1.size();
		y_dp = m1[0].size();
	}

	int x_path = 0, y_path = 0;
	if (!m2.isEmpty())
	{
		x_path = m2.size();
		y_path = m2[0].size();
	}
	m_martrixDp = QVector<QVector<double>>(x_dp, QVector<double>(y_dp, -1e99));
	m_martrixPath = QVector<QVector<int>>(x_path, QVector<int>(y_path, 0));

	for (int dp_i = 0; dp_i < x_dp; ++dp_i)
	{
		for (int dp_j = 0; dp_j < y_dp; ++dp_j)
		{
			m_martrixDp[dp_i][dp_j] = m1[dp_i][dp_j];
		}
	}

	for (int path_i = 0; path_i < x_path; ++path_i)
	{
		for (int path_j = 0; path_j < y_path; ++path_j)
		{
			m_martrixPath[path_i][path_j] = m2[path_i][path_j];
		}
	}

	debugMatrix = true;
}

void BlockAligner::saveDpPathMatrix(QVector<QVector<double>> m1, QVector<QVector<int>> m2, QVector<QVector<double>> m3)
{
	int x_dp = 0, y_dp = 0;
	if (!m1.isEmpty())
	{
		x_dp = m1.size();
		y_dp = m1[0].size();
	}

	int x_path = 0, y_path = 0;
	if (!m2.isEmpty())
	{
		x_path = m2.size();
		y_path = m2[0].size();
	}

	int x_sim = 0, y_sim = 0;
	if (!m2.isEmpty())
	{
		x_sim = m3.size();
		y_sim = m3[0].size();
	}
	m_martrixDp = QVector<QVector<double>>(x_dp, QVector<double>(y_dp, -1e99));
	m_martrixPath = QVector<QVector<int>>(x_path, QVector<int>(y_path, 0));
	m_martrixSim = QVector<QVector<double>>(x_sim, QVector<double>(y_sim, 0.0));

	for (int dp_i = 0; dp_i < x_dp; ++dp_i)
	{
		for (int dp_j = 0; dp_j < y_dp; ++dp_j)
		{
			m_martrixDp[dp_i][dp_j] = m1[dp_i][dp_j];
		}
	}

	for (int path_i = 0; path_i < x_path; ++path_i)
	{
		for (int path_j = 0; path_j < y_path; ++path_j)
		{
			m_martrixPath[path_i][path_j] = m2[path_i][path_j];
		}
	}

	for (int sim_i = 0; sim_i < x_sim; ++sim_i)
	{
		for (int sim_j = 0; sim_j < y_sim; ++sim_j)
		{
			m_martrixSim[sim_i][sim_j] = m3[sim_i][sim_j];
		}
	}

	debugMatrix = true;
}

void BlockAligner::clearAlignerHistory()
{
	if (m_nBlockResult.size() > 0)
	{
		m_nBlockResult.clear();
	}
}

QPair<double, double> BlockAligner::computeFinalSim(int i, int j, QVector<BlockObject>& doc1, QVector<BlockObject>& doc2)
{
	if (std::abs(i - j) > m_maxJump)
	{
		return { 0, -1e99 };
	}
	BlockObjectTools tools;
	double sim = tools.computeBlockSimilarity(doc1[i], doc2[j]);
	if (sim < 0.0)
		sim = 0.0;
	int N = doc1.size();
	int M = doc2.size();
	int D = std::max(N, M);

	double posPenalty = m_lambda * (double)std::abs(i - j) / D;

	// ---- 邻近偏置 bias ----
	double bias = m_gamma * std::exp(-(double)std::abs(i - j));

	// ---- 最终相似度 ----W
	double finalSim = sim - posPenalty + bias;
	//double finalSim = sim;
	//return { sim, clampSim(finalSim, -1.0, 1.0) };
	return { sim, finalSim};
}

inline double BlockAligner::softSigmoid(double x)
{
	return 1.0 / (1.0 + std::exp(-x));
}
