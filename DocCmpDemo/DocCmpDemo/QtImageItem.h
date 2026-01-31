#pragma once

#include <QGraphicsItem>
#include <QPainter>

class QtImageItem  : public QGraphicsItem
{
public:
	QtImageItem(QGraphicsItem *parent = nullptr);
	~QtImageItem();

	//ÊµÏÖ´¿Ðéº¯Êý
	QRectF boundingRect() const override;
	void paint(QPainter *painter, const QStyleOptionGraphicsItem *option,
		QWidget *widget) override;

	void setImage(QImage *image);
	QRectF getImage();

private:
	QImage* m_pImage = nullptr;
};
