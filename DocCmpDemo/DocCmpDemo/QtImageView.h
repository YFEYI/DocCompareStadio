#pragma once

#include <QWidget>
#include <QGraphicsView>
#include "ui_QtImageView.h"
#include <QResizeEvent>
#include <QDebug>
#include <QMenu>
#include "QtImageScene.h"
#include "QtCanvasItem.h"

//这是一个组件，用于可视化视口中 QGraphicsScene 的内容，支持滚动。
//将想要显示内容放入QGraphicsScence中，使用setSencen设置进View组件中
class QtImageView : public QGraphicsView
{
	Q_OBJECT

public:
	QtImageView(QWidget *parent = nullptr);
	~QtImageView();

	QString getViewStrID();
	void setViewStrID(QString nID);

	//作为组件和主界面的交互
	void resetViewData();
	void setImageToView(QImage &image);
	void resetImageToView();
	QImage captureImageRect();

	//作为组件管理子item
	void setImageToCanvas(QImage *image);

	//图像操作状态set方法
	void setMoveStatus(bool status);
	void setMagnify(bool status);
	void setRotate(bool status);
	void setRectangle(bool status);

private:
	Ui::QtImageViewClass ui;
	QPolygon m_qPolygon;
	QString m_strID = "view";

	QtImageItem* m_graphicsImageItem = nullptr;
	QtCanvasItem* m_graphicsImageCanvas = nullptr;

//图像暂存
	//QImage* m_pChosenImage = nullptr;
	QImage m_imgChosenImage;
	int m_nImageWidth = 0;
	int m_nImageHeight = 0;
	int m_nRotation = 0;
	QImage m_pCaptureImage;

//Scene
	QtImageScene* m_graphicsImageScene = nullptr;
	float m_fScale = 1.0;
	int m_nWidth = 0;
	int m_nHeight = 0;

//历史数据记录
	//记录鼠标按下数据
	QPointF m_pLastPos;
	//记录鼠标移动距离（图像移动）
	QPointF m_pMovePos = QPoint(0, 0);

//bool判断位
	//图像操作判断位
	bool m_bMove = false;
	bool m_bMagnify = false;
	bool m_bRotate = false;
	bool m_bRectangle = false;
	//鼠标操作判断位
	bool m_bLeftButton = false;
	bool m_bRightButton = false;
	bool m_bMidButton = false;
	
protected:
	//void resizeEvent(QResizeEvent *event);
	//void drawBackground(QPainter *painter, const QRectF &rect);
	void drawForeground(QPainter *painter, const QRectF &rect);
	void mouseMoveEvent(QMouseEvent *event) override;
	void mousePressEvent(QMouseEvent *event) override;
	void mouseReleaseEvent(QMouseEvent *event) override;
	void wheelEvent(QWheelEvent *event) override;

signals:
	void signalSetRotateClockwise();
	void signalSetRotateUnClockwise();
	void signalCaptureComplete(QImage image);

protected slots:
	void slotContextMenuReq(const QPoint &pos);
	void slotClearImage();
	void slotClearRectangle();

public slots:
	void slotSetRotateClockwise();
	void slotSetRotateUnClockwise();
	void slotCaptureImage();
};
