#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QtBaseGui.h"
#include "QtImageView.h"
#include <QFileDialog>
#include <QDebug>
#include <QButtonGroup>
#include <QMessageBox>

#include "ocr490_api.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <QDebug>

#include "DiffManager.h"
#include "DocumentObjectTools.h"

#include "QtOcrWaitDialog.h"
#include <QtConcurrent>
#include <opencv2/opencv.hpp>

class QtBaseGui : public QMainWindow
{
    Q_OBJECT

public:
    QtBaseGui(QWidget *parent = nullptr);
    ~QtBaseGui();
	void cancelAllBtnInGroup();

private:
	void init();
	void initConnect();
	void resetToolBtnGroup();

	void clearOCRTextResult();
	void clearGUI();
	void startOcrTask(int n);

	void useOcrProc(QImage &qimg, QVector<RowObject> &rowVec);
	void useOcrProc(QImage &qimg, QVector<RowObject> &rowVec, int point, bool b);

	QPair<QString, QString> makeDiffObjGitStyleHTML1(QString text1,QString text2, int b1, int b2);
	QPair<QString, QString> makeDiffObjGitStyleHTML2(DiffObject& obj);
	void makeDiffObjGitStyle2(BlockDiffResult & diff, QStringList &strVale1, QStringList &strValue2);
	inline QString htmlEscape(QString &s);

	void loadDllHandler(QString dllPath);
	bool clearDllHandler();

private:
	Ui::QtBaseGuiClass ui;

	HMODULE hOcrDll = nullptr;
	typedef void(*PFN_ocr490__set_use_warp)(bool b);
	typedef int(*PFN_ocr490_init)();
	typedef void(*PFN_ocr490_uninit)();
	typedef void(*PFN_ocr490_set_finish_callback)(OCRFinishedCallback, void*);
	typedef int(*PFN_ocr490_set_image_rgba)(const unsigned char*, int, int, int);
	typedef int(*PFN_ocr490_infer)();
	typedef int(*PFN_ocr490_get_count)();
	typedef int(*PFN_ocr490_get_box)(int, int*, int*, int*, int*);
	typedef int(*PFN_ocr490_get_confidence)(int, float*);
	typedef int(*PFN_ocr490_get_text_utf8)(int, char*, int);
	typedef void(*PFN_ocr490_get_debug_mat)(const unsigned char** data, int* w, int* h, int* step);

	typedef void(*PFN_ocr490_set_debug)(bool b);
	typedef void(*PFN_ocr490_set_use_gpu)(bool b);
	typedef void(*PFN_ocr490_set_model_path)(const char* path);

	PFN_ocr490__set_use_warp	ocr490_set_use_warp;
	PFN_ocr490_init               ocr490_init;
	PFN_ocr490_uninit             ocr490_uninit;
	PFN_ocr490_set_finish_callback ocr490_set_finish_callback;
	PFN_ocr490_set_image_rgba     ocr490_set_image_rgba;
	PFN_ocr490_infer              ocr490_infer;
	PFN_ocr490_get_count          ocr490_get_count;
	PFN_ocr490_get_box            ocr490_get_box;
	PFN_ocr490_get_confidence     ocr490_get_confidence;
	PFN_ocr490_get_text_utf8      ocr490_get_text_utf8;
	PFN_ocr490_get_debug_mat	ocr490_get_debug_mat;

	PFN_ocr490_set_debug	ocr490_set_debug;
	PFN_ocr490_set_use_gpu	ocr490_set_use_gpu;
	PFN_ocr490_set_model_path  ocr490_set_model_path;

	QString m_nApplicationBaseDir = "";

	//Í¼ÏñÔÝ´æ
	QImage* m_pChosenImage = nullptr;
	QImage m_imgChosenImage;

	QImage* m_pChosenImageL = nullptr;
	cv::Mat m_matResultMatL;
	QImage m_imgChosenImageL;
	int m_nImageWidthL = 0;
	int m_nImageHeightL = 0;
	
	QImage* m_pChosenImageR = nullptr;
	cv::Mat m_matResultMatR;
	QImage m_imgChosenImageR;
	int m_nImageWidthR = 0;
	int m_nImageHeightR = 0;

	QImage m_imgCaptureL;
	QImage m_imgCaptureR;
	
	//Scene
	QtImageScene* m_pLeftImageScene = nullptr;
	QtImageScene* m_pRightImageScene = nullptr;
	float m_fScaleL = 1.0;
	float m_fScaleR = 1.0;
	int m_nWidthL = 0;
	int m_nHeightL = 0;
	int m_nWidthR = 0;
	int m_nHeightR = 0;
	int m_nDiffCount = 0;

	QtImageItem* m_pLeftImageItem = nullptr;
	QtImageItem* m_pRightImageItem = nullptr;

	QtCanvasItem* m_pLeftImageCanvas = nullptr;
	QtCanvasItem* m_pRightImageCanvas = nullptr;

	QButtonGroup *m_toolBtnGroup = nullptr;
	bool m_bMoveButton = false;
	bool m_bMagnifyButton = false;
	bool m_bRotateButton = false;
	bool m_bRectangleButton = false;

	QList<QTreeWidgetItem *> m_nTreeItems;
	QList<QTreeWidgetItem *> m_nTreeRoots;
	/*QList<QTreeWidgetItem *> m_nTreeleaves;*/

	DiffManager *m_diffManager = nullptr;
	QVector<RowObject> m_vRowA;
	QVector<RowObject> m_vRowB;
	DocumentObject* m_oDocumentA = nullptr;
	DocumentObject* m_oDocumentB = nullptr;
	BlockAligner m_nAligner;
	QVector<BlockDiffResult> m_nBlockDiffResult;

	QtOcrWaitDialog* m_dialogWait = nullptr;
	QFutureWatcher<void> *m_watchOcrTask;

	bool m_bBlockConnect = false;
	bool m_bBlockAllConnect = false;

	qreal m_spendTime;

signals:
	void signalChosenImage(QString nID);
	void signalRotateClockwise();
	void signalRotateClockwiseL();
	void signalRotateClockwiseR();
	void signalRotateUnClockwise();
	void signalRotateUnClockwiseL();
	void signalRotateUnClockwiseR();
	void signalMakeTreeData();
	void signalMakeTreeDiffData();
	//void signalOcrFinished();

private slots:
	void slotCloseSoftware();
	void slotLoadImage();
	
	void slotClearCompareResult();
	void slotChosenImage(QString nID);
	void slotMoveBtnStatus();
	void slotMagnifyBtnStatus();
	void slotRectangleBtnStatus();
	void slotCaptureImage();
	void slotMakeTreeData();
	void slotMakeTreeDiffData();

	/*void slotCaptureCompleteL(QImage image);
	void slotCaptureCompleteR(QImage image);*/

	void slotOcrModuleStart();
	void slotOcrFinished();
	void slotResultItemClicked(QTreeWidgetItem *item, int column);
	void slotDiffResultItemClicked(QTreeWidgetItem *item, int column);

protected slots:
	void closeEvent(QCloseEvent *event)override;
};
