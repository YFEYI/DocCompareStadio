#include "QtImageItem.h"

QtImageItem::QtImageItem(QGraphicsItem *parent)
	: QGraphicsItem(parent)
{}

QtImageItem::~QtImageItem()
{}

QRectF QtImageItem::boundingRect() const
{
	QRectF rect(
		-(m_pImage->width()) / 2,
		-(m_pImage->height()) / 2,
		m_pImage->width(),
		m_pImage->height()
	);
	return rect;
}

void QtImageItem::paint(QPainter * painter, const QStyleOptionGraphicsItem * option, QWidget * widget)
{
	if (m_pImage != nullptr)
	{
		QPointF p(-(m_pImage->width()) / 2, -(m_pImage->height()) / 2);
		painter->drawImage(p, *m_pImage);

		painter->setPen(QPen(Qt::blue, 2, Qt::SolidLine));
		painter->setBrush(Qt::NoBrush);
		painter->drawRect(boundingRect());
		return;
	}
}

void QtImageItem::setImage(QImage * image)
{
	if (m_pImage == image)
		return;

	prepareGeometryChange();   //合法：在 Item 内部
	m_pImage = image;
	update();
}

QRectF QtImageItem::getImage()
{
	if (m_pImage)
	{
		return QRectF(
			-(m_pImage->width() / 2),
			-(m_pImage->height() / 2),
			m_pImage->width(),
			m_pImage->height());
	}
	return QRectF(0,0,0,0);
}

