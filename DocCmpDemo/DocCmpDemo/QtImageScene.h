#pragma once

#include <QGraphicsScene>
//这是一个场景，可以任由编程人员需要放置"2D 表面上可视化图形" 
//(例如:线条、矩形、文本，甚至自定义项目)
//QGraphicsScene是QGraphicsItem的容器
//要向场景添加项目，首先要构造一个 QGraphicsScene 对象。然后，你有两个选择：
//		1.通过调用 addItem（） 添加现有的 QGraphicsItem 对象，
//		2.或者你可以调用便利函数之一 addEllipse（）、addLine（）、addPath（）、
//		addPixmap（）、addPolygon（）、addRect（） 或 addText（），它们都返回指向新添加项目的指针。
class QtImageScene  : public QGraphicsScene
{
	Q_OBJECT

public:
	QtImageScene(QObject *parent = nullptr);
	~QtImageScene();

	//初始化Scene的大小
	void initSceneRect(QRectF rect);

};

