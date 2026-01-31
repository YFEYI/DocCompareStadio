#include "QtImageScene.h"

QtImageScene::QtImageScene(QObject *parent)
	: QGraphicsScene(parent)
{
	setBackgroundBrush(QColor(50, 50, 50));
}

QtImageScene::~QtImageScene()
{}

void QtImageScene::initSceneRect(QRectF rect)
{

}



