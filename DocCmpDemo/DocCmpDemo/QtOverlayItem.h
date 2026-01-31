#pragma once

#include <QGraphicsItem>

class QtOverlayItem  : public QGraphicsItem
{
	Q_OBJECT

public:
	QtOverlayItem(QGraphicsItem *parent = nullptr);
	~QtOverlayItem();

	QRectF boundingRect() const override;
	void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};
