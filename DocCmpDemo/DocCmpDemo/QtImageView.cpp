#include "QtImageView.h"

QtImageView::QtImageView(QWidget *parent)
	: QGraphicsView(parent)
{
	ui.setupUi(this);
	setMouseTracking(true);
	m_graphicsImageScene = new QtImageScene();
	setScene(m_graphicsImageScene);
	/*setTransformationAnchor(QGraphicsView::NoAnchor);
	setResizeAnchor(QGraphicsView::NoAnchor);
	setDragMode(QGraphicsView::NoDrag);*/

	setContextMenuPolicy(Qt::CustomContextMenu);
	connect(this, &QtImageView::customContextMenuRequested, this, &QtImageView::slotContextMenuReq);

	connect(this, &QtImageView::signalSetRotateClockwise, this, &QtImageView::slotSetRotateClockwise);
	connect(this, &QtImageView::signalSetRotateUnClockwise, this, &QtImageView::slotSetRotateUnClockwise);
	//connect(m_graphicsImageCanvas, &QtCanvasItem::signalUpdateCapture, this, &QtImageView::signalCaptureComplete);
}

QtImageView::~QtImageView()
{}

QString QtImageView::getViewStrID()
{
	return m_strID;
}

void QtImageView::setViewStrID(QString nID)
{
	m_strID = nID;
}

void QtImageView::resetViewData()
{
	m_qPolygon.clear();
	m_pLastPos = QPointF(0, 0);
	m_pMovePos = QPointF(0, 0);
	m_bMove = false;
	m_bMagnify = false;
	m_bRotate = false;
	m_bRectangle = false;
	m_bLeftButton = false;
	m_bRightButton = false;
	m_bMidButton = false;
}

void QtImageView::setImageToView(QImage &image)
{
	if (&image == nullptr)
	{
		return;
	}
	//m_pChosenImage = &image;
	m_imgChosenImage = image.copy();

	setImageToCanvas(&m_imgChosenImage);
	
	if (m_graphicsImageCanvas == nullptr)
	{
		return;
	}
	m_nImageWidth = image.width();
	m_nImageHeight = image.height();

	m_nWidth = width();
	m_nHeight = height();

	float fScaleW = (float)m_nWidth / (float)m_nImageWidth;
	float fScaleH = (float)m_nHeight / (float)m_nImageHeight;

	m_fScale = fScaleW < fScaleH ? fScaleW : fScaleH;
	
	m_graphicsImageScene->setSceneRect(m_graphicsImageCanvas->boundingRect().marginsAdded(
		QMarginsF(m_nImageWidth / 2, m_nImageHeight / 2, m_nImageWidth / 2, m_nImageHeight / 2)));

	//先清空历史变换
	resetTransform();

	scale(m_fScale, m_fScale);
	resetViewData();
	update();
}

void QtImageView::resetImageToView()
{
	if (m_graphicsImageCanvas == nullptr)
	{
		return;
	}
	setImageToCanvas(&m_imgChosenImage);

	m_nImageWidth = m_imgChosenImage.width();
	m_nImageHeight = m_imgChosenImage.height();

	resetViewData();
	update();
}

void QtImageView::setImageToCanvas(QImage *image)
{
	if (m_graphicsImageCanvas == nullptr)
	{
		m_graphicsImageCanvas = new QtCanvasItem();
		m_graphicsImageScene->addItem(m_graphicsImageCanvas);
	}
	m_graphicsImageCanvas->setImageOnCanvas(image);
}

QImage QtImageView::captureImageRect()
{
	if (m_qPolygon.isEmpty())
	{
		return m_pCaptureImage;
	}
	QRect rt = m_qPolygon.boundingRect();
	m_pCaptureImage =
		m_graphicsImageCanvas->makeImageCapture(rt, QCoreApplication::applicationDirPath(), getViewStrID());
	return m_pCaptureImage;
}

//void QtImageView::resizeEvent(QResizeEvent *event)
//{
//	auto size = event->size();
//	int width = size.width();
//	int height = size.height();
//	//qDebug() << "resizeEvent width= " << width << "height = " << height; 
//	auto rect = QRectF(-width / 2, -height / 2, width, height);
//	scene()->setSceneRect(rect);
//	qDebug() << "resizeEvent = " << scene()->sceneRect();
//}

void QtImageView::drawForeground(QPainter * painter, const QRectF & rect)
{
	QRegion r1(sceneRect().left(), sceneRect().top(), sceneRect().width(), sceneRect().height());
	QRect viewRect(sceneRect().left(), sceneRect().top(), sceneRect().width(), sceneRect().height());
	painter->setPen(QPen(Qt::white, 5, Qt::SolidLine));
	painter->drawRect(viewRect);
	QRegion r2(m_qPolygon);
	if (m_qPolygon.boundingRect().width() > 0 || m_qPolygon.boundingRect().height() > 0)
	{
		r1 = r1.subtracted(r2);
		QPainterPath path;
		path.addRegion(r1);

		painter->setPen(QPen(Qt::NoPen));//设置画笔形式 
		painter->setBrush(QColor(132, 132, 132, 200));
		painter->drawPath(path);

		painter->setBrush(Qt::NoBrush);
		painter->setPen(QPen(Qt::blue, 5, Qt::SolidLine));//设置画笔形式 
		painter->drawPolygon(m_qPolygon);
	}
}

void QtImageView::mousePressEvent(QMouseEvent * event)
{
	QPoint viewPoint = event->pos();
	QPointF scenePoint = mapToScene(viewPoint);
	
	QPoint ptOffset = QPoint(sceneRect().x(), sceneRect().y());

	QPoint ptFirst = QPoint(scenePoint.x() - ptOffset.x(), scenePoint.y() - ptOffset.y());

	if (event->button() == Qt::MouseButton::LeftButton && m_bRectangle == true)
	{//矩形选框
		m_bLeftButton = true;
		setCursor(Qt::CrossCursor);
		if (m_qPolygon.size() != 0)
		{
			m_qPolygon.clear();
		}
		m_qPolygon.append(scenePoint.toPoint());
		m_qPolygon.append(scenePoint.toPoint());
		m_qPolygon.append(scenePoint.toPoint());
		m_qPolygon.append(scenePoint.toPoint());
		//qDebug() << QStringLiteral("[框选]鼠标左键按下{%1，%2}").arg(scenePoint.x()).arg(scenePoint.y());
	}
	else if (event->button() == Qt::MouseButton::LeftButton && m_bMove == true)
	{//移动
		m_bLeftButton = true;
		setCursor(Qt::ClosedHandCursor);
		m_pLastPos = scenePoint;
		//m_pLastPos = viewPoint;
		//qDebug() << QStringLiteral("[移动]鼠标左键按下{%1，%2}").arg(m_pLastPos.x()).arg(m_pLastPos.y());
	}
	QGraphicsView::mousePressEvent(event);
	viewport()->update();		//刷新界面
}

void QtImageView::mouseMoveEvent(QMouseEvent *event)
{
	QPoint viewPoint = event->pos();
	QPointF scenePoint = mapToScene(viewPoint);
	if (m_bLeftButton == true && m_bMove == true)
	{
		/*QPointF delta = scenePoint - m_pLastPos;
		QPointF delta = viewPoint - m_pLastPos;
		translate(delta.x(), delta.y());
		qDebug() << QStringLiteral("[移动]delta{%1，%2}").arg(delta.x()).arg(delta.y());
		m_pLastPos = scenePoint;
		m_pLastPos = viewPoint;
		qDebug() << QStringLiteral("[移动]鼠标左键移动{%1，%2}").arg(m_pLastPos.x()).arg(m_pLastPos.y());
		return;*/
	}
	if (m_bLeftButton == true && m_bRectangle == true)
	{
		QPoint pt = m_qPolygon.point(0);
		m_qPolygon.setPoint(1, scenePoint.x(), pt.y());
		m_qPolygon.setPoint(2, scenePoint.x(), scenePoint.y());
		m_qPolygon.setPoint(3, pt.x(), scenePoint.y());
		//qDebug() << QStringLiteral("[框选]鼠标左键移动{%1，%2}").arg(scenePoint.x()).arg(scenePoint.y());
	}
	QGraphicsView::mouseMoveEvent(event);
	viewport()->update();		//刷新界面
}

void QtImageView::mouseReleaseEvent(QMouseEvent * event)
{
	QPoint viewPoint = event->pos();
	QPointF scenePoint = mapToScene(viewPoint);
	if (event->button() == Qt::MouseButton::LeftButton)
	{
		m_bLeftButton = false;
		//qDebug() << QStringLiteral("鼠标左键释放{%1，%2}").arg(viewPoint.x()).arg(viewPoint.y());
	}
	//QPoint viewPoint = event->pos();
	//QPointF scenePoint = mapToScene(viewPoint);
	//QPoint ptOffset = QPoint(sceneRect().x(), sceneRect().y());

	//QPolygon polygon = m_qPolygon;
	//polygon.translate(-ptOffset);

	//if (event->button() == Qt::MouseButton::LeftButton)
	//{
	//	m_bLeftButton = false;
	//	qDebug() << QStringLiteral("鼠标左键释放{%1，%2}").arg(scenePoint.x()).arg(scenePoint.y());
	//	QPolygon py;
	//	for (int n = 0; n < polygon.size(); n++)
	//	{
	//		QPoint pt = polygon.at(n);
	//		if (pt.x() <= 20 || pt.x() >= (sceneRect().width() - 20) || pt.y() <= 20 || pt.y() >= (sceneRect().height() - 20))
	//		{
	//			QPoint ptTeam = pt;
	//			if (pt.x() <= 20)
	//			{
	//				ptTeam = QPoint(10, ptTeam.y());
	//			}
	//			if (pt.x() >= (sceneRect().width() - 20))
	//			{
	//				ptTeam = QPoint(sceneRect().width() - 20, ptTeam.y());
	//			}
	//			if (pt.y() <= 20)
	//			{
	//				ptTeam = QPoint(ptTeam.x(), 20);
	//			}
	//			if (pt.y() >= (sceneRect().height() - 20))
	//			{
	//				ptTeam = QPoint(ptTeam.x(), (sceneRect().height() - 20));
	//			}
	//			py.append(ptTeam);
	//		}
	//		else
	//		{
	//			py.append(pt);
	//		}
	//	}
	//	if (py.boundingRect().width() > 30 && py.boundingRect().height() > 30)
	//	{
	//		//
	//	}
		QGraphicsView::mouseReleaseEvent(event);
	/*}*/
}

void QtImageView::wheelEvent(QWheelEvent * event)
{
	if (m_bMagnify == true) 
	{
		const double scaleFactor = 1.15;
		if (event->angleDelta().y() > 0)
			scale(scaleFactor, scaleFactor);
		else
			scale(1.0 / scaleFactor, 1.0 / scaleFactor);
	}
}

void QtImageView::slotClearImage()
{
	/*if (m_graphicsImageCanvas)
	{
		scene()->removeItem(m_graphicsImageCanvas);
		delete m_graphicsImageCanvas;
		m_graphicsImageCanvas = nullptr;
	}
*/
	slotClearRectangle();
	QImage imgEmpty = QImage();
	m_imgChosenImage = imgEmpty.copy();

	setImageToCanvas(&m_imgChosenImage);
}

void QtImageView::slotClearRectangle()
{
	if (m_qPolygon.boundingRect().width() > 0 || m_qPolygon.boundingRect().height() > 0)
	{
		m_qPolygon.clear();
		update();
	}
}

void QtImageView::setMoveStatus(bool status)
{
	m_bMove = status;
	if (m_graphicsImageCanvas)
	{
		m_graphicsImageCanvas->setMoveStatus(m_bMove);
	}
	m_bMagnify = false;
	m_bRotate = false;
	m_bRectangle = false;
}

void QtImageView::setMagnify(bool status)
{
	m_bMove = false;
	m_bMagnify = status;
	m_bRotate = false;
	m_bRectangle = false;
}

void QtImageView::setRotate(bool status)
{
	m_bMove = false;
	m_bMagnify = false;
	m_bRotate = status;
	m_bRectangle = false;
}

void QtImageView::setRectangle(bool status)
{
	m_bMove = false;
	m_bMagnify = false;
	m_bRotate = false;
	m_bRectangle = status;
}

void QtImageView::slotSetRotateClockwise()
{
	if (m_graphicsImageCanvas == nullptr)
	{
		return;
	}
	//m_graphicsImageCanvas->setTransformOriginPoint(m_graphicsImageCanvas->boundingRect().center());
	m_nRotation += 90;
	//m_graphicsImageCanvas->setRotation(abs(m_nRotation % 360));
	if (m_imgChosenImage.width() > 0 && m_imgChosenImage.height() > 0)
	{
		QTransform t;
		t.rotate(90);
		m_imgChosenImage = m_imgChosenImage.transformed(t);
		resetImageToView();
	}
}
void QtImageView::slotSetRotateUnClockwise()
{
	if (m_graphicsImageCanvas == nullptr)
	{
		return;
	}
	//m_graphicsImageCanvas->setTransformOriginPoint(m_graphicsImageCanvas->boundingRect().center());
	m_nRotation += -90;
	//m_graphicsImageCanvas->setRotation(abs(m_nRotation % 360));

	if (m_imgChosenImage.width() > 0 && m_imgChosenImage.height() > 0)
	{
		QTransform t;
		t.rotate(-90);
		QImage rotateImg = m_imgChosenImage.transformed(t);
		m_imgChosenImage = m_imgChosenImage = rotateImg.copy();
		resetImageToView();
	}
}

void QtImageView::slotCaptureImage()
{
	if (m_qPolygon.isEmpty())
	{
		return;
	}
	QRect rt = m_qPolygon.boundingRect();
	m_pCaptureImage = 
		m_graphicsImageCanvas->makeImageCapture(rt, QCoreApplication::applicationDirPath(), getViewStrID());
	emit signalCaptureComplete(m_pCaptureImage);
}

void QtImageView::slotContextMenuReq(const QPoint &pos)
{
	QMenu rightButtonMenu("operation", this);
	QAction* clearImage = new QAction(QStringLiteral("清空图像"));
	QAction* clearRectangle = new QAction(QStringLiteral("清空选区"));
	rightButtonMenu.addAction(clearImage);
	rightButtonMenu.addAction(clearRectangle);
	connect(clearImage, &QAction::triggered, this, &QtImageView::slotClearImage);
	connect(clearRectangle, &QAction::triggered, this, &QtImageView::slotClearRectangle);
	rightButtonMenu.exec(mapToGlobal(pos));
	rightButtonMenu.deleteLater();
}

