// ocr490_api.h
#pragma once

#ifdef OCR490_EXPORT
#define OCR_API __declspec(dllexport)
#else
#define OCR_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif
// ===== 回调类型（可选）=====
typedef void(*OCRFinishedCallback)(int count, void* userData);

// ===== init前设置 ======
OCR_API void ocr490_set_use_warp(bool b);

// ===== 生命周期 =====
OCR_API int  ocr490_init();
OCR_API void ocr490_uninit();

// ===== init设置 ======
OCR_API void ocr490_set_debug(bool b);
OCR_API void ocr490_set_use_gpu(bool b);
OCR_API void ocr490_set_model_path(const char* path);

// ===== 回调注册（可选）=====
OCR_API void ocr490_set_finish_callback(
	OCRFinishedCallback cb,
	void* userData
);

// ===== 设置图像（RGBA）=====
OCR_API int  ocr490_set_image_rgba(
	const unsigned char* data,
	int width,
	int height,
	int stride
);

// ===== 执行 OCR（同步）=====
OCR_API int  ocr490_infer();   // 返回识别条数
OCR_API int  ocr490_infer_batch(int batch);   // 返回识别条数

// ===== 结果查询 =====
OCR_API int  ocr490_get_count();

OCR_API int  ocr490_get_box(
	int index,
	int* x,
	int* y,
	int* w,
	int* h
);

OCR_API int  ocr490_get_confidence(
	int index,
	float* confidence
);

// 文本：UTF-8
// 返回：需要的长度（含 '\0'）
OCR_API int  ocr490_get_text_utf8(
	int index,
	char* buffer,
	int bufferSize
);

OCR_API void ocr490_get_debug_mat(const unsigned char** data, int* w, int* h, int* step);

#ifdef __cplusplus
}
#endif