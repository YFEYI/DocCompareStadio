#pragma once
#include <iostream>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QDebug>
#include <QImage>
#include <QGraphicsSceneMouseEvent>
#include "QtImageItem.h"

class QtCanvasItem  : public QGraphicsItem
{
public:
	QtCanvasItem(QGraphicsItem *parent = nullptr);
	~QtCanvasItem();
	QRectF boundingRect() const override;
	void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
	void setImageOnCanvas(QImage* image);
	void updateZoomScale(QSize imageSize);
	QImage makeImageCapture(QRectF rt, QString outputString,QString imageName);
	void setMoveStatus(bool status);

private:
	QString m_strID = "view";

	//图片展示GraphicsItem
	QtImageItem* m_pItemOnCanvas = nullptr;
	//图像Item的位置显示
	QPointF m_nHistoryMousePosition;
	QPointF m_nHistoryPlace;
	//想要展示的图片的指针
	QImage* m_pImageOnCanvas = nullptr;
	QImage m_imgCapture;
	qreal m_nZoomScale = 1.0;
	qreal m_scaleValue;
	QPointF m_nPreviewPoint;

	//
	bool m_bIsMove = false;
	bool m_bLeftButton = false;
	bool m_bRightButton = false;
	bool m_bMouseLeftDown = false;

protected:
	void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
	void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
	void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
	//void wheelEvent(QGraphicsSceneWheelEvent *event) override;
signals:
	void signalUpdateCapture(QImage image);
};
