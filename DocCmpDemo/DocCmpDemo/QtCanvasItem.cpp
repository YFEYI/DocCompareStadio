#include "QtCanvasItem.h"

QtCanvasItem::QtCanvasItem(QGraphicsItem *parent)
	: QGraphicsItem(parent)
{
	
}

QtCanvasItem::~QtCanvasItem()
{}

QRectF QtCanvasItem::boundingRect() const
{
	if (m_pItemOnCanvas)
	{
		qreal x = -(m_pImageOnCanvas->width() / 2);
		qreal y = -(m_pImageOnCanvas->height() / 2);
		qreal width = m_pImageOnCanvas->width();
		qreal height = m_pImageOnCanvas->height();
		QRectF rectF(x, y, width, height);
		return rectF;
	}
	 //qDebug() << "CanvosItem::boundingRect() = " << scene()->sceneRect();
	return QRectF();
}

void QtCanvasItem::paint(QPainter * painter, const QStyleOptionGraphicsItem * option, QWidget * widget)
{
	painter->setPen(QPen(Qt::red, 5, Qt::DashLine));
	painter->setBrush(Qt::NoBrush);
	painter->drawRect(boundingRect());
}

void QtCanvasItem::setImageOnCanvas(QImage * image)
{

	if (!image)
		return;
	if (!m_pItemOnCanvas)
	{
		m_pItemOnCanvas = new QtImageItem(this);
		if (scene())
			scene()->addItem(m_pItemOnCanvas);
	}
	m_pImageOnCanvas = image;
	m_pItemOnCanvas->setImage(m_pImageOnCanvas);

	update();

	////设置新的图像到Canvas
	//if (m_pImageOnCanvas && scene())
	//{
	//	scene()->removeItem(m_pItemOnCanvas);
	//}
	//// 2. 删除旧 item
	//delete m_pItemOnCanvas;
	//// 3. 创建新 item

	//m_pItemOnCanvas = new QtImageItem(this);
	//m_pImageOnCanvas = image;	//图像指针向新的image(其实一直都没变过)
	//m_pItemOnCanvas->setImage(m_pImageOnCanvas);
	update();
}

void QtCanvasItem::updateZoomScale(QSize imageSize)
{
	int nWidth, nHeight;
	nWidth = imageSize.width();
	nHeight = imageSize.height();

	QRectF rect = scene()->sceneRect();
	qreal w_scale = rect.width() * 1.0 / nWidth;
	qreal h_scale = rect.height() * 1.0 / nHeight;
	m_nZoomScale = w_scale < h_scale ? w_scale : h_scale;
	qDebug() << "Zoom Scale:" << m_nZoomScale;
	//m_pItemOnCanvas->setScale(m_nZoomScale);
	//setScale(m_nZoomScale);
	m_nHistoryPlace = m_pItemOnCanvas->pos();
}

QImage QtCanvasItem::makeImageCapture(QRectF rt, QString outputString, QString imageName)
{
	if (m_pImageOnCanvas != nullptr || !rt.isEmpty())
	{
		qDebug() << QStringLiteral("传入区域位置：{%1，%2，%3，%4}")
			.arg(rt.x()).arg(rt.y()).arg(rt.width()).arg(rt.height());
		int width = rt.width();
		int height = rt.height();
		QRectF itemRect = m_pItemOnCanvas->mapFromScene(rt).boundingRect();
		qDebug() << QStringLiteral("映射区域位置：{%1，%2，%3，%4}")
			.arg(itemRect.x()).arg(itemRect.y()).arg(itemRect.width()).arg(itemRect.height());
		qreal offsetX = itemRect.x() + m_pImageOnCanvas->width() / 2;
		qreal offsetY = itemRect.y() + m_pImageOnCanvas->height() / 2;
		itemRect.setX(offsetX);
		itemRect.setY(offsetY);
		itemRect.setWidth(width);
		itemRect.setHeight(height);
		qDebug() << QStringLiteral("绘制区域位置：{%1，%2，%3，%4}")
			.arg(itemRect.x()).arg(itemRect.y()).arg(itemRect.width()).arg(itemRect.height());
		QRectF capRect = itemRect.toAlignedRect().intersected(m_pImageOnCanvas->rect());
		m_imgCapture = m_pImageOnCanvas->copy(capRect.toRect());
		m_imgCapture.save(QStringLiteral("%1/%2.jpg").arg(outputString).arg(imageName));
		return m_imgCapture;
	}
}

void QtCanvasItem::setMoveStatus(bool status)
{
	m_bIsMove = status;
}


void QtCanvasItem::mousePressEvent(QGraphicsSceneMouseEvent * event)
{
	if (event ->button() == Qt::LeftButton|| m_bIsMove == true)
	{
		//记录鼠标点下位置nPoint,Canvas内的信息
		QPointF nPoint = event->pos();
		//转换为上一级Scene中的坐标信息
		m_nPreviewPoint = mapToScene(nPoint);
		//qDebug() << "left button pressed, point(" << nPoint.x() << "," << nPoint.y() << ")";
	}
	//if (event ->button() == Qt::LeftButton)
	//{
	//	QPointF nPoint = event->pos();
	//	m_nHistoryPlace = event->pos();
	//	qDebug() << "left button pressed, point(" << nPoint.x() << "," << nPoint.y() << ")";
	//}
	//else if(event->button() == Qt::RightButton)
	//{
	//	//开启移动开关
	//	m_bIsMove = true;
	//	//记录鼠标点下位置nPoint,Canvas内的信息
	//	QPointF nPoint = event->pos();
	//	//转换为上一级Scene中的坐标信息
	//	m_nPreviewPoint = mapToScene(nPoint);
	//	qDebug() << "right button pressed, point in scene (" << m_nPreviewPoint.x() << "," << m_nPreviewPoint.y() << ")";
	//}
}
void QtCanvasItem::mouseMoveEvent(QGraphicsSceneMouseEvent * event)
{
	//移动事件不关系鼠标的press情况，不能使用event->button判断
	if(event->button() == Qt::LeftButton || m_bIsMove == true)
	{
		//获得鼠标移动的坐标信息，并也转化为父Scene的信息
		QPointF m_nNewPoint = mapToScene(event->pos());
		//计算移动偏差
		QPointF deltaPoint = (m_nNewPoint - m_nPreviewPoint);
		//移动画布Canvas，子Item也会随着移动
		moveBy(deltaPoint.x(), deltaPoint.y());
		//更新旧坐标位置信息
		m_nPreviewPoint = m_nNewPoint;
		//qDebug() << "move to point(" << m_nNewPoint.x() << "," << m_nNewPoint.y() << ")";
	}
	//qDebug() << "move to point(" << event->pos().x() << "," << event->pos().y() << ")";
}

void QtCanvasItem::mouseReleaseEvent(QGraphicsSceneMouseEvent * event)
{
	if (event->button() == Qt::LeftButton || m_bIsMove == true)
	{
		//m_bIsMove = false;
	}
}



//
//void QtCanvasItem::wheelEvent(QGraphicsSceneWheelEvent * event)
//{
//	if (event->delta() > 0 && m_nZoomScale >= 50)
//	{
//		return;
//	}
//	else if (event->delta() < 0 && m_nZoomScale <= 0.01)
//	{
//		//return;
//	}
//	else
//	{
//		//暂存缩放参数
//		qreal nOrignalScale = m_nZoomScale;
//		//根据滚轮调整缩放比例
//		if (event->delta() > 0)
//		{
//			m_nZoomScale *= 1.1;
//		}
//		else
//		{
//			m_nZoomScale *= 0.9;
//		}
//		setScale(m_nZoomScale);
//		qDebug() << "current scale " << nOrignalScale << "->" << m_nZoomScale;
//		QPointF nNewPlace = m_pItemOnCanvas->pos();
//		QPointF deltaP = m_nHistoryPlace - nNewPlace;
//		if (event->delta() > 0)
//		{
//			moveBy(-deltaP.x() * 0.1, -deltaP.y() * 0.1);
//			//qDebug() << "move to {" << -deltaP.x() * 0.1 << "," << -deltaP.y() * 0.1 <<"}";
//		}
//		else
//		{
//			moveBy(deltaP.x() * 0.1, deltaP.y() * 0.1);
//			//qDebug() << "move to {" << deltaP.x() * 0.1 << "," << deltaP.y() * 0.1 << "}";
//		}
//		m_nHistoryPlace = nNewPlace;
//		
//	}
//}





