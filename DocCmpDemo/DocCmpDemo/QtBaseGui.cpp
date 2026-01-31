#include "QtBaseGui.h"

QtBaseGui::QtBaseGui(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
	m_nApplicationBaseDir = QCoreApplication::applicationDirPath();
	setWindowIcon(QIcon(":/QtBaseGui/image/LogoDY64.ico"));
	setWindowTitle(QStringLiteral("文本比对 v0.01"));
	//showFullScreen();
	init();
	initConnect();
}

QtBaseGui::~QtBaseGui()
{}

void QtBaseGui::init()
{
	ui.closeBtn->setIcon(QIcon(":/QtBaseGui/close-large-fill.png"));
	ui.toolZoom->setIcon(QIcon(":/QtBaseGui/image/zoom-in-fill.png"));
	ui.toolMove->setIcon(QIcon(":/QtBaseGui/image/drag-move-2-line.png"));
	ui.toolRect->setIcon(QIcon(":/QtBaseGui/image/rectangle-line.png"));

	ui.toolClockwise->setIcon(QIcon(":/QtBaseGui/image/clockwise-fill.png"));
	ui.toolUnClockwise->setIcon(QIcon(":/QtBaseGui/image/anticlockwise-fill.png"));

	ui.toolClockwiseL->setIcon(QIcon(":/QtBaseGui/image/clockwise-fill.png"));
	ui.toolUnClockwiseL->setIcon(QIcon(":/QtBaseGui/image/anticlockwise-fill.png"));

	ui.toolClockwiseR->setIcon(QIcon(":/QtBaseGui/image/clockwise-fill.png"));
	ui.toolUnClockwiseR->setIcon(QIcon(":/QtBaseGui/image/anticlockwise-fill.png"));

	ui.toolZoom->setCheckable(true);
	ui.toolMove->setCheckable(true);
	ui.toolRect->setCheckable(true);

	m_toolBtnGroup = new QButtonGroup(this);
	m_toolBtnGroup->addButton(ui.toolZoom);
	m_toolBtnGroup->addButton(ui.toolMove);
	m_toolBtnGroup->addButton(ui.toolRect);
	m_toolBtnGroup->setExclusive(false);

	ui.leftGraphics->setViewStrID("left");
	ui.rightGraphics->setViewStrID("right");

	ui.treeWidget->setColumnCount(1);
	ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });

	m_diffManager = new DiffManager();
	m_oDocumentA = new DocumentObject();
	m_oDocumentB = new DocumentObject();
}

void QtBaseGui::initConnect()
{
	connect(ui.closeBtn, &QToolButton::clicked, this, &QtBaseGui::slotCloseSoftware);
	//缩放、移动、裁切
	connect(ui.toolZoom, &QToolButton::clicked, this, &QtBaseGui::slotMagnifyBtnStatus);
	connect(ui.toolMove, &QToolButton::clicked, this, &QtBaseGui::slotMoveBtnStatus);
	connect(ui.toolRect, &QToolButton::clicked, this, &QtBaseGui::slotRectangleBtnStatus);
	//旋转
	connect(ui.toolClockwise, &QToolButton::clicked, this, &QtBaseGui::signalRotateClockwise);
	connect(ui.toolUnClockwise, &QToolButton::clicked, this, &QtBaseGui::signalRotateUnClockwise);
	connect(ui.toolClockwiseL, &QToolButton::clicked, this, &QtBaseGui::signalRotateClockwiseL);
	connect(ui.toolUnClockwiseL, &QToolButton::clicked, this, &QtBaseGui::signalRotateUnClockwiseL);
	connect(ui.toolClockwiseR, &QToolButton::clicked, this, &QtBaseGui::signalRotateClockwiseR);
	connect(ui.toolUnClockwiseR, &QToolButton::clicked, this, &QtBaseGui::signalRotateUnClockwiseR);
	//选择一张图片
	connect(this, &QtBaseGui::signalChosenImage, this, &QtBaseGui::slotChosenImage);
	connect(ui.loadImageButtonL, &QPushButton::clicked, this, &QtBaseGui::slotLoadImage);
	connect(ui.loadImageButtonR, &QPushButton::clicked, this, &QtBaseGui::slotLoadImage);
	//与GraphicsView通信，旋转
	connect(this, &QtBaseGui::signalRotateClockwise, ui.leftGraphics,&QtImageView::signalSetRotateClockwise);
	connect(this, &QtBaseGui::signalRotateClockwise, ui.rightGraphics, &QtImageView::signalSetRotateClockwise);
	connect(this, &QtBaseGui::signalRotateUnClockwise, ui.leftGraphics, &QtImageView::signalSetRotateUnClockwise);
	connect(this, &QtBaseGui::signalRotateUnClockwise, ui.rightGraphics, &QtImageView::signalSetRotateUnClockwise);

	connect(this, &QtBaseGui::signalRotateClockwiseL, ui.leftGraphics, &QtImageView::signalSetRotateClockwise);
	connect(this, &QtBaseGui::signalRotateUnClockwiseL, ui.leftGraphics, &QtImageView::signalSetRotateUnClockwise);
	connect(this, &QtBaseGui::signalRotateClockwiseR, ui.rightGraphics, &QtImageView::signalSetRotateClockwise);
	connect(this, &QtBaseGui::signalRotateUnClockwiseR, ui.rightGraphics, &QtImageView::signalSetRotateUnClockwise);
	
	/*connect(ui.captureImageButton, &QPushButton::clicked, ui.leftGraphics, &QtImageView::slotCaptureImage);
	connect(ui.captureImageButton, &QPushButton::clicked, ui.rightGraphics, &QtImageView::slotCaptureImage);*/

	connect(ui.captureImageButton, &QPushButton::clicked, this, &QtBaseGui::slotCaptureImage);
	//connect(ui.captureImageButton, &QPushButton::clicked, this, &QtBaseGui::slotCaptureImage);
	connect(ui.compareBtn, &QPushButton::clicked, this, &QtBaseGui::slotOcrModuleStart);
	connect(ui.clearBtn, &QPushButton::clicked, this, &QtBaseGui::slotClearCompareResult);
	//回调通信
	/*connect(ui.leftGraphics, &QtImageView::signalCaptureComplete, this, &QtBaseGui::slotCaptureCompleteL);
	connect(ui.rightGraphics, &QtImageView::signalCaptureComplete, this, &QtBaseGui::slotCaptureCompleteR);*/

	connect(this, &QtBaseGui::signalMakeTreeData, this, &QtBaseGui::slotMakeTreeData);
	connect(this, &QtBaseGui::signalMakeTreeDiffData, this, &QtBaseGui::slotMakeTreeDiffData);

	//connect(this, &QtBaseGui::signalOcrFinished, this, &QtBaseGui::slotOcrFinished);
	ui.comboBox->addItem(QStringLiteral("单Block"));
	ui.comboBox->addItem(QStringLiteral("多Block"));
	//ui.comboBox->addItem(QStringLiteral("Merge"));

	ui.comboBox->setCurrentIndex(0);
	connect(ui.comboBox,
		QOverload<int>::of(&QComboBox::currentIndexChanged),
		this,
		[this](int index) {
		qDebug() << "Selected index:" << index;
	});
	
}

//关闭软件
void QtBaseGui::slotCloseSoftware()
{
	this->close();
}

//关闭软件提示信息
void QtBaseGui::closeEvent(QCloseEvent *event)
{
	int ret = QMessageBox::question(
		this,
		QStringLiteral("退出程序"),
		QStringLiteral("确定要退出吗？"),
		QMessageBox::Yes | QMessageBox::No,
		QMessageBox::No
	);
	if (ret == QMessageBox::Yes)
	{
		// 清理工作
		event->accept();   // 允许关闭
	}
	else
	{
		event->ignore();   // 拒绝关闭
	}
}
//加载图片
void QtBaseGui::slotLoadImage()
{
	QString file = QFileDialog::getOpenFileName(
		this,
		QStringLiteral("请选择一张图片"),
		QString("C:/Users/YFEYI/Pictures/Camera Roll"),
		QString("Image(*.png *.jpg *.jpeg *.tif *.tiff *.bmp)")
	);
	qDebug() << "image your chosen: " << file;

	if (file.isEmpty())
	{
		return;
	}
	m_imgChosenImage = QImage(file);	//m_pChosenImage指向新的image

	QPushButton* btn = qobject_cast<QPushButton*>(sender());
	if (btn == ui.loadImageButtonL)
	{
		m_imgChosenImageL = m_imgChosenImage.copy();	//m_pChosenImage指向新的image
		emit signalChosenImage("L");
	}
	else
	{
		m_imgChosenImageR = m_imgChosenImage.copy();	//m_pChosenImage指向新的image
		emit signalChosenImage("R");
	}
	//m_imgChosenImage = QImage();
}

void QtBaseGui::slotChosenImage(QString nID)
{
	//图像显示逻辑
	if (m_imgChosenImage.width() > 0 && m_imgChosenImage.height() > 0)
	{
		resetToolBtnGroup();
		nID == "L" ?
			ui.leftGraphics->setImageToView(m_imgChosenImageL) :
			ui.rightGraphics->setImageToView(m_imgChosenImageR);
	}
}


void QtBaseGui::slotClearCompareResult()
{
	clearGUI();
	clearOCRTextResult();
}

void QtBaseGui::clearGUI()
{
	if (ui.treeWidget->topLevelItemCount() != 0)
	{
		ui.treeWidget->clear();
	}

	ui.label1->clear();
	ui.label2->clear();

	ui.resultTitle->setText(QStringLiteral("差异细节"));
	m_nDiffCount = 0;
	ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });
	ui.blockText1->clear();
	ui.blockText2->clear();
}

void QtBaseGui::clearOCRTextResult()
{
	m_vRowA.clear();
	m_vRowB.clear();
	delete m_oDocumentA;
	m_oDocumentA = nullptr;
	delete m_oDocumentB;
	m_oDocumentB = nullptr;
	m_nAligner.clearAlignerHistory();
	m_nBlockDiffResult.clear();
}

//取消toolbutton的选中
void QtBaseGui::cancelAllBtnInGroup()
{
	for (const auto btn : m_toolBtnGroup->buttons())
	{
		btn->setStatusTip("0");
		btn->setChecked(false);
	}
	m_bMagnifyButton = false;
	m_bMoveButton = false;
	m_bRectangleButton = false;
	m_bRotateButton = false;

	ui.leftGraphics->setMagnify(false);
	ui.rightGraphics->setMagnify(false);

	ui.leftGraphics->setMoveStatus(false);
	ui.rightGraphics->setMoveStatus(false);

	ui.leftGraphics->setRectangle(false);
	ui.rightGraphics->setRectangle(false);
}

//重置toolbutton group
void QtBaseGui::resetToolBtnGroup()
{
	cancelAllBtnInGroup();
	setCursor(Qt::ArrowCursor);
}

//手动互斥按钮组1 Magnify
void QtBaseGui::slotMagnifyBtnStatus()
{
	if (m_bMagnifyButton == false)
	{
		cancelAllBtnInGroup();
		m_bMagnifyButton = true;
		ui.toolZoom->setStatusTip("1");
		ui.toolZoom->setChecked(true);
		setCursor(Qt::SizeAllCursor);
		ui.leftGraphics->setMagnify(true);
		ui.rightGraphics->setMagnify(true);
	}
	else
	{
		m_bMagnifyButton = false;
		ui.toolZoom->setStatusTip("0");
		ui.toolZoom->setChecked(false);
		setCursor(Qt::ArrowCursor);
		ui.leftGraphics->setMagnify(false);
		ui.rightGraphics->setMagnify(false);
	}
}
//手动互斥按钮组2 Move
void QtBaseGui::slotMoveBtnStatus()
{
	if (m_bMoveButton == false)
	{
		cancelAllBtnInGroup();
		m_bMoveButton = true;
		ui.toolMove->setStatusTip("1");
		ui.toolMove->setChecked(true);
		setCursor(Qt::OpenHandCursor);
		ui.leftGraphics->setMoveStatus(true);
		ui.rightGraphics->setMoveStatus(true);
	}
	else
	{
		m_bMoveButton = false;
		ui.toolMove->setStatusTip("0");
		ui.toolMove->setChecked(false);
		setCursor(Qt::ArrowCursor);
		ui.leftGraphics->setMoveStatus(false);
		ui.rightGraphics->setMoveStatus(false);
	}
}
//手动互斥按钮组3 Rectangle
void QtBaseGui::slotRectangleBtnStatus()
{
	if (m_bRectangleButton == false)
	{
		cancelAllBtnInGroup();
		m_bRectangleButton = true;
		ui.toolRect->setStatusTip("1");
		ui.toolRect->setChecked(true);
		setCursor(Qt::CrossCursor);
		ui.leftGraphics->setRectangle(true);
		ui.rightGraphics->setRectangle(true);
	}
	else
	{
		m_bRectangleButton = false;
		ui.toolRect->setStatusTip("0");
		ui.toolRect->setChecked(false);
		setCursor(Qt::ArrowCursor);
		ui.leftGraphics->setRectangle(false);
		ui.rightGraphics->setRectangle(false);
	}
}

void QtBaseGui::slotCaptureImage()
{
	m_imgCaptureL = ui.leftGraphics->captureImageRect();
	m_imgCaptureR = ui.rightGraphics->captureImageRect();

	QPixmap pixL = QPixmap::fromImage(m_imgCaptureL);
	QPixmap pixR = QPixmap::fromImage(m_imgCaptureR);

	QPixmap scaledPixL = pixL.scaled(
		ui.labelL->size(),          // 目标尺寸
		Qt::KeepAspectRatio,       // 等比
		Qt::SmoothTransformation   // 高质量
	);
	QPixmap scaledPixR = pixR.scaled(
		ui.labelR->size(),          // 目标尺寸
		Qt::KeepAspectRatio,       // 等比
		Qt::SmoothTransformation   // 高质量
	);
	ui.labelL->setPixmap(scaledPixL);
	ui.labelL->setAlignment(Qt::AlignCenter);

	ui.labelR->setPixmap(scaledPixR);
	ui.labelR->setAlignment(Qt::AlignCenter);
}

//void QtBaseGui::slotCaptureCompleteL(QImage image)
//{
//	if (image.width() > 0 && image.height() > 0)
//	{
//		return;
//	}
//	QPixmap pixmap = QPixmap::fromImage(image);
//	ui.labelL->setPixmap(pixmap);
//}
//
//void QtBaseGui::slotCaptureCompleteR(QImage image)
//{
//	if (image.width() > 0 && image.height() > 0)
//	{
//		return;
//	}
//	QPixmap pixmap = QPixmap::fromImage(image);
//	ui.labelR->setPixmap(pixmap);
//}

void QtBaseGui::startOcrTask(int n)
{
	//useOcrProc(m_imgCaptureL, m_vRowA);
	//useOcrProc(m_imgCaptureR, m_vRowB);
	QElapsedTimer timer;
	timer.start();
	bool textCorrection = ui.textCorrecbtion->isChecked();
	useOcrProc(m_imgCaptureL, m_vRowA, 0 ,textCorrection);
	useOcrProc(m_imgCaptureR, m_vRowB, 1 ,textCorrection);
	m_spendTime = timer.elapsed()/1000;
}

void QtBaseGui::useOcrProc(QImage & qimg, QVector<RowObject>& rowVec, int point, bool b)
{
	//QImage rgba = qimg.convertToFormat(QImage::Format_RGBA8888);
	QImage rgba = qimg.convertToFormat(QImage::Format_RGB888);
	const unsigned char* data = rgba.bits();
	int width = rgba.width();
	int height = rgba.height();
	int stride = rgba.bytesPerLine();

	ocr490_set_use_warp(b);
	qDebug() << QStringLiteral("文本矫正功能：%1").arg(b);

	//加载ocr dll缓存
	ocr490_init();
	ocr490_set_debug(true);
	ocr490_set_image_rgba(data, width, height, stride);
	ocr490_infer();

	qDebug() << QStringLiteral("Ocr完成，row：%1").arg(ocr490_get_count());
	QStringList textList;
	QVector<QRect> rectVec;
	QVector<float> scoreVec;
	for (int i = 0; i < ocr490_get_count(); ++i)
	{
		int x, y, w, h;
		float score;

		ocr490_get_box(i, &x, &y, &w, &h);
		ocr490_get_confidence(i, &score);

		// 先问需要多大的 buffer
		int need = ocr490_get_text_utf8(i, nullptr, 0);

		QByteArray buf(need, '\0');
		ocr490_get_text_utf8(i, buf.data(), buf.size());

		QString text = QString::fromUtf8(buf.constData());
		QRect rt(x, y, w, h);

		textList << text;
		rectVec << rt;
		scoreVec << score;

		/*qDebug() << "Text:" << text
			<< "Rect:" << x << y << w << h
			<< "Conf:" << score;*/
	}

	//保存ocr 结果图像；
	const unsigned char* matData;
	int w, h, step;
	ocr490_get_debug_mat(&matData, &w, &h, &step);
	if (matData == nullptr)
	{
		qDebug() << "Error: data is null!";
	}
	try
	{
		cv::Mat matDebug(h, w, CV_8UC3, const_cast<unsigned char*>(matData), step);

		if (point == 0)
		{
			m_matResultMatL.release();
			m_matResultMatL = matDebug.clone();
		}
		else
		{
			m_matResultMatR.release();
			m_matResultMatR = matDebug.clone();
		}
	}
	catch (const cv::Exception& e)
	{
		qDebug() << "debug img error " << e.what();
	}

	DiffManager::getRowtools().makeRowVecFromOcrResult(rowVec, textList, rectVec, scoreVec, ocr490_get_count());

	//释放ocr dll缓存
	ocr490_uninit();
	//emit signalOcrFinished();
}

void QtBaseGui::useOcrProc(QImage & qimg, QVector<RowObject> &rowVec)
{
	//QImage rgba = qimg.convertToFormat(QImage::Format_RGBA8888);
	QImage rgba = qimg.convertToFormat(QImage::Format_RGB888);
	const unsigned char* data = rgba.bits();
	int width = rgba.width();
	int height = rgba.height();
	int stride = rgba.bytesPerLine();

	//加载ocr dll缓存
	if (true)
	{
		ocr490_set_use_warp(true);
	}
	ocr490_init();
	
	ocr490_set_image_rgba(data, width, height, stride);
	ocr490_infer();
	qDebug() << QStringLiteral("Ocr完成，row：%1").arg(ocr490_get_count());
	QStringList textList;
	QVector<QRect> rectVec;
	QVector<float> scoreVec;
	for (int i = 0; i < ocr490_get_count(); ++i)
	{
		int x, y, w, h;
		float score;

		ocr490_get_box(i, &x, &y, &w, &h);
		ocr490_get_confidence(i, &score);

		// 先问需要多大的 buffer
		int need = ocr490_get_text_utf8(i, nullptr, 0);

		QByteArray buf(need, '\0');
		ocr490_get_text_utf8(i, buf.data(), buf.size());

		QString text = QString::fromUtf8(buf.constData());
		QRect rt(x, y, w, h);

		textList << text;
		rectVec << rt;
		scoreVec << score;

		/*qDebug() << "Text:" << text
			<< "Rect:" << x << y << w << h
			<< "Conf:" << score;*/
	}
	DiffManager::getRowtools().makeRowVecFromOcrResult(rowVec, textList, rectVec, scoreVec, ocr490_get_count());
	//释放ocr dll缓存
	ocr490_uninit();
	//emit signalOcrFinished();
}

QPair<QString, QString> QtBaseGui::makeDiffObjGitStyleHTML1(QString text1, QString text2, int b1, int b2)
{
	if (b1 == -1)
	{
		QString spaceRepeated = QString(" ").repeated(text2.size());
		QString str1 = QString("<span style='color:#2E7D32; background: #FFF8E1;'> %1</span>").arg(htmlEscape(spaceRepeated));
		QString str2 = QString("<span style='color:#2E7D32; background: #FFF8E1;'>+%1</span>").arg(htmlEscape(text2));
		return { str1,str2 };
	}
	else if (b2 == -1)
	{
		QString spaceRepeated = QString(" ").repeated(text1.size());
		QString str1 = QString("<span style='color:#C62828; background: #FFF8E1;'> %1</span>").arg(htmlEscape(text1));
		QString str2 = QString("<span style='color:#C62828; background: #FFF8E1;'>+%1</span>").arg(htmlEscape(spaceRepeated));
		return { str1,str2 };
	}
	else
	{
		QString str1 = QString("<span style='background: #FFF8E1;'>%1</span>").arg(htmlEscape(text1));
		QString str2 = QString("<span style='background: #FFF8E1;'>%1</span>").arg(htmlEscape(text2));
		return { str1,str2 };
	}
}

QPair<QString, QString> QtBaseGui::makeDiffObjGitStyleHTML2(DiffObject & obj)
{
	if (obj.op == DiffObject::Delete) {
		//QString str1 = QString("");
		QString str1 = QString("<span style='color:#C62828; background: #FFF8E1;'>-%1</span>").arg(htmlEscape(obj.textA));
		QString str2 = QString("<span style='color:#C62828; background: #FFF8E1;'> %1</span>").arg("");
		return { str1 ,str2 };
	}
	else if (obj.op == DiffObject::Insert) {
		QString str1 = QString("<span style='color:#2E7D32; background: #FFF8E1;'> %1</span>").arg("");
		//QString str2 = QString("");
		QString str2 = QString("<span style='color:#2E7D32; background: #FFF8E1;'>+%1</span>").arg(htmlEscape(obj.textB));
		return { str1 ,str2 };
	}
	else if (obj.op == DiffObject::Replace) {
		QString str1 = QString("<span style='color:#C62828; background: #FFF8E1;'>-%1</span>").arg(htmlEscape(obj.textA));
		//QString str2 = QString("");
		QString str2 = QString("<span style='color:#2E7D32; background: #FFF8E1;'>+%1</span>").arg(htmlEscape(obj.textB));
		return { str1 ,str2 };
	}
	else {
		return { QString("%1").arg(htmlEscape(obj.textA)) ,QString("%1").arg(htmlEscape(obj.textB)) };
	}
}

void QtBaseGui::slotOcrModuleStart()
{
	//清理界面缓存
	clearGUI();
	clearOCRTextResult();

	QString dllPath =
		QCoreApplication::applicationDirPath()
		+ "/OCR490.dll";
	
	loadDllHandler(dllPath);
	
	if (!hOcrDll) {
		qDebug() << "LoadLibrary failed:" << GetLastError();
		return;
	}

	ocr490_set_use_warp = (PFN_ocr490__set_use_warp)GetProcAddress(hOcrDll, "ocr490_set_use_warp");
	ocr490_init = (PFN_ocr490_init)GetProcAddress(hOcrDll, "ocr490_init");
	ocr490_uninit = (PFN_ocr490_uninit)GetProcAddress(hOcrDll, "ocr490_uninit");
	ocr490_set_image_rgba = (PFN_ocr490_set_image_rgba)GetProcAddress(hOcrDll, "ocr490_set_image_rgba");
	ocr490_infer = (PFN_ocr490_infer)GetProcAddress(hOcrDll, "ocr490_infer");
	ocr490_get_count = (PFN_ocr490_get_count)GetProcAddress(hOcrDll, "ocr490_get_count");
	ocr490_get_box = (PFN_ocr490_get_box)GetProcAddress(hOcrDll, "ocr490_get_box");
	ocr490_get_confidence = (PFN_ocr490_get_confidence)GetProcAddress(hOcrDll, "ocr490_get_confidence");
	ocr490_get_text_utf8 = (PFN_ocr490_get_text_utf8)GetProcAddress(hOcrDll, "ocr490_get_text_utf8");
	ocr490_get_debug_mat = (PFN_ocr490_get_debug_mat)GetProcAddress(hOcrDll, "ocr490_get_debug_mat");

	ocr490_set_debug = (PFN_ocr490_set_debug)GetProcAddress(hOcrDll, "ocr490_set_debug");
	ocr490_set_use_gpu = (PFN_ocr490_set_use_gpu)GetProcAddress(hOcrDll, "ocr490_set_use_gpu");
	ocr490_set_model_path = (PFN_ocr490_set_model_path)GetProcAddress(hOcrDll, "ocr490_get_debug_mat");

	m_dialogWait = new QtOcrWaitDialog(this);
	//waitDlg->setWindowModality(Qt::ApplicationModal);
	m_dialogWait->setAttribute(Qt::WA_DeleteOnClose);
	m_dialogWait->setModal(true);
	m_dialogWait->setProgressInfomation(-1, QStringLiteral("正在提取文字(1 - 1)"));
	m_dialogWait->show();
	QFuture<void> future = QtConcurrent::run([=]() {
		startOcrTask(100);   // 真正耗时任务
	});

	m_watchOcrTask = new QFutureWatcher<void>(this);
	connect(m_watchOcrTask, &QFutureWatcher<void>::finished, this, &QtBaseGui::slotOcrFinished);
	m_watchOcrTask->setFuture(future);
}

void QtBaseGui::slotOcrFinished()
{
	if (m_vRowA.isEmpty() || m_vRowB.isEmpty())
	{
		return;
	}

	if (m_dialogWait != nullptr && m_dialogWait->isModal())
	{
		m_dialogWait->close();
		m_dialogWait->deleteLater();
	}
	m_watchOcrTask->deleteLater();

	QString currentDate = QDateTime::currentDateTime().toString("yyyy_MM_dd_hh_mm_ss");
	QString strSaveDirWithTime = QString(QString("%1/%2/[%3]%4")).arg(m_nApplicationBaseDir).arg("debugimage").arg(m_spendTime).arg(currentDate);
	QDir saveDirWithTime(strSaveDirWithTime);
	if (!saveDirWithTime.exists())
	{
		saveDirWithTime.mkpath(strSaveDirWithTime);
	}

	// OCR 完成
	QFile outL(QString("%1/%2").arg(strSaveDirWithTime).arg("left.txt"));
	QFile outR(QString("%1/%2").arg(strSaveDirWithTime).arg("right.txt"));

	if (outL.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		QTextStream out(&outL);
		for (auto row : m_vRowA)
		{
			out << row.m_nCleanText + "\n";
		}
	}
	outL.close();

	if (outR.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		QTextStream out(&outR);
		for (auto row : m_vRowB)
		{
			out << row.m_nCleanText + "\n";
		}
	}
	outR.close();


	if (m_matResultMatL.cols > 0 && m_matResultMatL.rows > 0)
	{
		QString path = QString("%1/%2.jpg").arg(strSaveDirWithTime).arg("Left");
		cv::String strPath = cv::String((const char *)path.toLocal8Bit());
		cv::imwrite(strPath, m_matResultMatL);
	}
	if (m_matResultMatR.cols > 0 && m_matResultMatR.rows > 0)
	{
		QString path = QString("%1/%2.jpg").arg(strSaveDirWithTime).arg("Right");
		cv::String strPath = cv::String((const char *)path.toLocal8Bit());
		cv::imwrite(strPath, m_matResultMatR);
	}

	int nA, nB;
	if (m_oDocumentA == nullptr)
	{
		m_oDocumentA = new DocumentObject();
	}
	if (m_oDocumentB == nullptr)
	{
		m_oDocumentB = new DocumentObject();
	}
	if (!m_vRowA.isEmpty() && !m_vRowB.isEmpty())
	{
		nA = DiffManager::getRowtools().collectionCleanRowObject2Doc(m_oDocumentA->m_vRows, m_vRowA);
		nB = DiffManager::getRowtools().collectionCleanRowObject2Doc(m_oDocumentB->m_vRows, m_vRowB);
	}

	if (ui.comboBox->currentIndex() == 0) 
	{
		if (nA != 0 && nB != 0)
		{
			DiffManager::getBlocktools().buildBlocksAll(m_oDocumentA->m_vBlocks, m_vRowA);
			DiffManager::getBlocktools().buildBlocksAll(m_oDocumentB->m_vBlocks, m_vRowB);
		}
		m_nAligner = DiffManager::getDocumenttools().makeDocumentAligner(*m_oDocumentA, *m_oDocumentB);
		m_nBlockDiffResult = DiffManager::getDocumenttools().makeDocumentDiffs(*m_oDocumentA, *m_oDocumentB, m_nAligner);
		emit signalMakeTreeDiffData();
	}

	if (ui.comboBox->currentIndex() == 1)
	{
		if (nA != 0 && nB != 0)
		{
			DiffManager::getBlocktools().buildBlocks(m_oDocumentA->m_vBlocks, m_vRowA);
			DiffManager::getBlocktools().buildBlocks(m_oDocumentB->m_vBlocks, m_vRowB);
		}
		m_nAligner = DiffManager::getDocumenttools().makeDocumentAligner(*m_oDocumentA, *m_oDocumentB);
		m_nBlockDiffResult = DiffManager::getDocumenttools().makeDocumentDiffs(*m_oDocumentA, *m_oDocumentB, m_nAligner);
		emit signalMakeTreeData();
	}
}

void QtBaseGui::slotMakeTreeData()
{
	if (m_nAligner.m_nBlockResult.size() == 0)
	{
		return;
	}
	if (m_nTreeItems.size() != 0)
	{
		m_nTreeItems.clear();
	}
	ui.treeWidget->clear();
	ui.treeWidget->setColumnCount(1);
	ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });
	int nCount = 0;
	int nDiffCount = 0;
	int rootCount = m_nAligner.m_nBlockResult.size();
	for (int root = 0; root < rootCount; ++root)
	{
		QString strItemTitle;
		QColor colorItemTitle;
		int blockA = m_nAligner.m_nBlockResult[root].first;
		int blockB = m_nAligner.m_nBlockResult[root].second;
		if (blockA == -1)
		{
			strItemTitle += QStringLiteral("[INSERT] 插入%1").arg(nCount);
			colorItemTitle = QColor("#2E7D32");
		}
		else if (blockB == -1)
		{
			strItemTitle += QStringLiteral("[DELETE] 删除%1").arg(nCount);
			colorItemTitle = QColor("#C62828");
		}
		else {
			strItemTitle += QStringLiteral("[MATCH]  匹配%1").arg(nCount);
			colorItemTitle = QColor("#000000");
		}

		QTreeWidgetItem *rootItem = new QTreeWidgetItem();
		rootItem->setText(0, strItemTitle);
		rootItem->setTextColor(0, colorItemTitle);
		rootItem->setData(0, Qt::UserRole, root);
		rootItem->setData(1, Qt::UserRole, m_nAligner.m_nBlockResult[root].first);
		rootItem->setData(2, Qt::UserRole, m_nAligner.m_nBlockResult[root].second);
		//rootItem->setFlags(rootItem->flags() & ~Qt::ItemIsSelectable);

		QList<QTreeWidgetItem *> m_nTreeleaves;
		auto result = m_nBlockDiffResult[root].segments;
		for (int leaf = 0; leaf < result.size(); ++leaf)
		{
			DiffObject obj = result[leaf];
			QTreeWidgetItem *leafItem = new QTreeWidgetItem();

			switch (obj.op)
			{
			case DiffObject::Equal:
				if (false)
				{
					//leafItem->setText(0, QStringLiteral("[EQUAL] 同步 %1 ").arg(leaf));
					leafItem->setText(0, QStringLiteral("[EQUAL] 同步"));
					leafItem->setData(0, Qt::UserRole, leaf);
					m_nTreeleaves.append(leafItem);
				}
				break;
			case DiffObject::Insert:
				//leafItem->setText(0, QStringLiteral("[INSERT] 插入 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[INSERT] 插入"));
				leafItem->setTextColor(0, QColor("#2E7D32"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			case DiffObject::Delete:
				//leafItem->setText(0, QStringLiteral("[DELETE] 删除 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[DELETE] 删除"));
				leafItem->setTextColor(0, QColor("#C62828"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			case DiffObject::Replace:
				//leafItem->setText(0, QStringLiteral("[REPLACE] 替换 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[REPLACE] 替换"));
				leafItem->setTextColor(0, QColor("#000099"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			default:
				break;
			}
		}
		m_nDiffCount = nDiffCount;
		ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });
		if (!m_nTreeleaves.isEmpty())
		{
			//strItemTitle += QStringLiteral(" [差异]%1").arg(m_nTreeleaves.size());
			strItemTitle += QStringLiteral(" [差异]");
			rootItem->setText(0, strItemTitle);
			rootItem->setTextColor(0, QColor("#C62828"));
		}
		rootItem->addChildren(m_nTreeleaves);
		m_nTreeRoots.append(rootItem);
		nCount++;
	}
	ui.treeWidget->addTopLevelItems(m_nTreeRoots);
	if (m_bBlockAllConnect == true)
	{
		disconnect(ui.treeWidget, &QTreeWidget::itemClicked, this, &QtBaseGui::slotDiffResultItemClicked);
		m_bBlockAllConnect = false;
	}
	if (m_bBlockConnect == true)
	{
		disconnect(ui.treeWidget, &QTreeWidget::itemClicked, this, &QtBaseGui::slotResultItemClicked);
		m_bBlockConnect = false;
	}
	m_bBlockConnect = connect(ui.treeWidget, &QTreeWidget::itemClicked, this, &QtBaseGui::slotResultItemClicked);
	
	//把展开步骤post 到事件队列尾部，“等 Qt 把 UI、layout、viewport 都弄完再展开”
	QTimer::singleShot(0, ui.treeWidget, [=]() {
		ui.treeWidget->expandAll();
	});

	if (hOcrDll != nullptr)
	{
		clearDllHandler();
	}
}

void QtBaseGui::slotMakeTreeDiffData()
{
	if (m_nAligner.m_nBlockResult.size() == 0)
	{
		return;
	}
	ui.treeWidget->clear();
	ui.treeWidget->setColumnCount(1);
	ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });

	if (m_nTreeRoots.size() != 0)
	{
		m_nTreeRoots.clear();
	}
	/*if (m_nTreeleaves.size() != 0)
	{
		m_nTreeleaves.clear();
	}*/

	int rootCount = m_nAligner.m_nBlockResult.size();
	int nDiffCount = 0;
	for (int root = 0; root < rootCount; ++root)
	{
		QTreeWidgetItem *rootItem = new QTreeWidgetItem();
		rootItem->setText(0, QStringLiteral("文本块%1").arg(root + 1));
		rootItem->setData(0, Qt::UserRole, root);
		rootItem->setData(1, Qt::UserRole, m_nAligner.m_nBlockResult[root].first);
		rootItem->setData(2, Qt::UserRole, m_nAligner.m_nBlockResult[root].second);
		rootItem->setFlags(rootItem->flags() & ~Qt::ItemIsSelectable);

		QList<QTreeWidgetItem *> m_nTreeleaves;
		auto result = m_nBlockDiffResult[root].segments;
		for (int leaf = 0; leaf < result.size(); leaf++)
		{
			DiffObject obj = result[leaf];
			QTreeWidgetItem *leafItem = new QTreeWidgetItem();

			switch (obj.op)
			{
			case DiffObject::Equal:
				if (false)
				{
					//leafItem->setText(0, QStringLiteral("[EQUAL] 同步 %1 ").arg(leaf));
					leafItem->setText(0, QStringLiteral("[EQUAL] 同步"));
					leafItem->setData(0, Qt::UserRole, leaf);
					m_nTreeleaves.append(leafItem);
				}
				break;
			case DiffObject::Insert:
				//leafItem->setText(0, QStringLiteral("[INSERT] 插入 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[INSERT] 插入"));
				leafItem->setTextColor(0, QColor("#2E7D32"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			case DiffObject::Delete:
				//leafItem->setText(0, QStringLiteral("[DELETE] 删除 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[DELETE] 删除"));
				leafItem->setTextColor(0, QColor("#62828"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			case DiffObject::Replace:
				//leafItem->setText(0, QStringLiteral("[REPLACE] 替换 %1 ").arg(leaf));
				leafItem->setText(0, QStringLiteral("[REPLACE] 替换"));
				leafItem->setTextColor(0, QColor("#000099"));
				leafItem->setData(0, Qt::UserRole, leaf);
				nDiffCount++;
				m_nTreeleaves.append(leafItem);
				break;
			default:
				break;
			}
		}
		rootItem->addChildren(m_nTreeleaves);
		m_nTreeRoots.append(rootItem);
	}
	ui.treeWidget->addTopLevelItems(m_nTreeRoots);

	m_nDiffCount = nDiffCount;
	ui.treeWidget->setHeaderLabels({ QStringLiteral("检测到差异数：%1").arg(m_nDiffCount) });

	if (m_bBlockConnect == true)
	{
		disconnect(ui.treeWidget, &QTreeWidget::itemClicked,this, &QtBaseGui::slotResultItemClicked);
		m_bBlockConnect = false;
	}
	if (m_bBlockAllConnect == true)
	{
		disconnect(ui.treeWidget, &QTreeWidget::itemClicked, this, &QtBaseGui::slotDiffResultItemClicked);
		m_bBlockAllConnect = false;
	}
	m_bBlockAllConnect = connect(ui.treeWidget, &QTreeWidget::itemClicked, this, &QtBaseGui::slotDiffResultItemClicked);

	//把展开步骤post 到事件队列尾部，“等 Qt 把 UI、layout、viewport 都弄完再展开”
	QTimer::singleShot(0, ui.treeWidget, [=]() {
		ui.treeWidget->expandAll();
	});

}


void QtBaseGui::slotResultItemClicked(QTreeWidgetItem * item, int column)
{
	int leaf, root;
	if (item->parent() == nullptr && item->childCount() == 0)
	{
		//block级差异
		leaf = -1;
		root = item->data(0, Qt::UserRole).toInt();
		int block1 = item->data(1, Qt::UserRole).toInt();
		int block2 = item->data(2, Qt::UserRole).toInt();
		QPair<QString, QString> strPair =
			makeDiffObjGitStyleHTML1(m_nBlockDiffResult[root].mergedTextA, m_nBlockDiffResult[root].mergedTextB, block1, block2);
		QString left = strPair.first.replace("\n", "<br>");
		QString right = strPair.second.replace("\n", "<br>");
		ui.blockText1->setHtml(left);
		ui.blockText2->setHtml(right);
		ui.label1->setHtml(left);
		ui.label2->setHtml(right);
	}
	if (item->parent() != nullptr && item->childCount() == 0)
	{
		leaf = item->data(0, Qt::UserRole).toInt();
		root = item->parent()->data(0, Qt::UserRole).toInt();
		QStringList blockStr1, blockStr2;
		makeDiffObjGitStyle2(m_nBlockDiffResult[root], blockStr1, blockStr2);

		QString left = blockStr1.join("");
		QString right = blockStr2.join("");
		left.replace("\n", "<br>");
		right.replace("\n", "<br>");
		ui.blockText1->setHtml(left);
		ui.blockText2->setHtml(right);

		DiffObject obj = m_nBlockDiffResult[root].segments[leaf];
		QPair<QString, QString> strPair = makeDiffObjGitStyleHTML2(obj);

		QString strLeftDiff = strPair.first;
		QString strRightDiff = strPair.second;
		int leafCount = item->parent()->childCount();
		if (leaf > 0)
		{
			DiffObject objPrev = m_nBlockDiffResult[root].segments[leaf - 1];
			strLeftDiff = objPrev.textA.right(5) + strLeftDiff;
			strRightDiff = objPrev.textB.right(5) + strRightDiff;
		}
		if (leaf < leafCount - 1)
		{
			DiffObject objNext = m_nBlockDiffResult[root].segments[leaf + 1];
			strLeftDiff = strLeftDiff + objNext.textA.left(5);
			strRightDiff = strRightDiff + objNext.textB.left(5);
		}

		//ui.resultTitle->setText(QStringLiteral("差异细节 %1-%2").arg(root).arg(leaf));
		ui.resultTitle->setText(QStringLiteral("差异细节"));
		strLeftDiff.replace("\n", "<br>");
		strRightDiff.replace("\n", "<br>");
		ui.label1->setHtml(strLeftDiff);
		ui.label2->setHtml(strRightDiff);
	}
}

void QtBaseGui::slotDiffResultItemClicked(QTreeWidgetItem * item, int column)
{
	if (item->childCount() != 0)
	{
		//父节点，不展开直接返回
		return;
	}
	int leaf = item->data(0, Qt::UserRole).toInt();
	if (item->parent() == nullptr)
	{
		//根节点，直接返回
		return;
	}
	int root = item->parent()->data(0, Qt::UserRole).toInt();

	QStringList blockStr1, blockStr2;

	makeDiffObjGitStyle2(m_nBlockDiffResult[root], blockStr1, blockStr2);

	QString left = blockStr1.join("");
	QString right = blockStr2.join("");
	left.replace("\n", "<br>");
	right.replace("\n", "<br>");
	ui.blockText1->setHtml(left);
	ui.blockText2->setHtml(right);

	DiffObject obj = m_nBlockDiffResult[root].segments[leaf];
	QPair<QString, QString> strPair = makeDiffObjGitStyleHTML2(obj);

	QString strLeftDiff = strPair.first;
	QString strRightDiff = strPair.second;
	int leafCount = item->parent()->childCount();
	if (leaf > 0)
	{
		DiffObject objPrev = m_nBlockDiffResult[root].segments[leaf-1];
		strLeftDiff = objPrev.textA.right(5) + strLeftDiff;
		strRightDiff = objPrev.textB.right(5) + strRightDiff;
	}
	if (leaf < leafCount - 1)
	{
		DiffObject objNext = m_nBlockDiffResult[root].segments[leaf + 1];
		strLeftDiff = strLeftDiff + objNext.textA.left(5);
		strRightDiff = strRightDiff + objNext.textB.left(5);
	}

	//ui.resultTitle->setText(QStringLiteral("差异 %1-%2").arg(root).arg(leaf));
	ui.resultTitle->setText(QStringLiteral("差异细节"));
	strLeftDiff.replace("\n", "<br>");
	strRightDiff.replace("\n", "<br>");
	ui.label1->setHtml(strLeftDiff);
	ui.label2->setHtml(strRightDiff);
}

void QtBaseGui::makeDiffObjGitStyle2(BlockDiffResult & diff, QStringList & strValue1, QStringList & strValue2)
{
	for (DiffObject& obj : diff.segments)
	{
		//先删除后添加
		QPair<QString, QString> strPair = makeDiffObjGitStyleHTML2(obj);
		//插入
		if (obj.lenA > obj.lenB)
		{
			//strValue1.append(htmlEscape(obj.textA));
			strValue1.append(strPair.first);
			strValue2.append(strPair.second);
		}
		//删除
		else if (obj.lenA < obj.lenB)
		{
			strValue1.append(strPair.first);
			strValue2.append(strPair.second);
			//strValue2.append(htmlEscape(obj.textB));
		}
		else
		{
			strValue1.append(strPair.first);
			strValue2.append(strPair.second);
		}
	}
}

inline QString QtBaseGui::htmlEscape(QString & s)
{
	QString out = s;
	//out.replace("&", "&amp;");
	//out.replace("<", "&lt;");
	//out.replace(">", "&gt;");
	//out.replace("\"", "&quot;");
	//out.replace("'", "&#39;");
	return out;
}

void QtBaseGui::loadDllHandler(QString dllPath)
{
	hOcrDll = LoadLibrary(dllPath.toStdString().c_str());
}

bool QtBaseGui::clearDllHandler()
{
	bool ok = FreeLibrary(hOcrDll);
	hOcrDll = nullptr;
	return ok;
}

//inline QString QtBaseGui::htmlEscape(QString & s)
//{
//	QString out = s;
//	out.replace("&", "&amp;");
//	out.replace("<", "&lt;");
//	out.replace(">", "&gt;");
//	out.replace("\"", "&quot;");
//	out.replace("'", "&#39;");
//	return out;
//}



