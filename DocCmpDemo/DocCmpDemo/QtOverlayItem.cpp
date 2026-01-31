#include "QtOverlayItem.h"

QtOverlayItem::QtOverlayItem(QGraphicsItem *parent)
	: QGraphicsItem(parent)
{}

QtOverlayItem::~QtOverlayItem()
{}

QRectF QtOverlayItem::boundingRect() const
{
	return QRectF();
}

void QtOverlayItem::paint(QPainter * painter, const QStyleOptionGraphicsItem * option, QWidget * widget)
{
}
