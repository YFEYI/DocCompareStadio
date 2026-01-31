#pragma once
#include <QObject>
class DiffObject
{
public:
	enum DiffOp
	{
		Equal,
		Insert,
		Delete,
		Replace
	};
	DiffOp op;	// Equal / Insert / Delete
	QString textA;	// 原稿片段（Delete/Equal 有内容）
	QString textB;	// 设计稿片段（Insert/Equal 有内容）
	bool isMerge = false; //是否整理replace

	int startA = -1;	// 在原稿 block 文本中的起始索引
	int lenA = 0;

	int startB = -1;	// 在设计稿 block 文本中的起始索引
	int lenB = 0;
};

