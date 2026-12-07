#pragma once

#include "CharGrid.h"
#include "TextGrid.h"
#include <opencv2/freetype.hpp>
class TextView
{
protected:
	cv::Scalar   m_GridBGN    = cv::Scalar(255, 255, 255);
	cv::Scalar   m_GridBGA    = cv::Scalar(127, 127, 255);
	cv::Scalar   m_CellText   = cv::Scalar(255,   0,   0);
	cv::Scalar   m_StatusBG   = cv::Scalar(  0,   0,  64);
	cv::Scalar   m_StatusText = cv::Scalar(255, 255, 255);
	int          m_CellFontWeight = 19;
	int          m_StatusFontWeight;
	cv::Ptr<cv::freetype::FreeType2> m_FreeType;
public:
	CharGrid    *m_CharGrid;
	TextGrid     m_TextGrid;
	int          m_StatusScale = 1;
	int          m_Rows;
	int          m_Columns;
	cv::Mat      m_TextImage;
	cv::Mat      m_BaseImage;
	cv::Point2i  m_CursorPos = cv::Point2i(-1, -1);
	TextView(int columns, int rows);
	void SetData(CharGrid* grid);
	void DrawCellRect(cv::Point2i cell, cv::Scalar color, int thick);
	void DrawCellChar(cv::Point2i cell, cv::Scalar color, char ch);
	void DrawStatusText(cv::Point2i cell, cv::Scalar color, std::string text);
	void DrawStatusRect(cv::Point2i cell, int w, cv::Scalar color, int thick);
	void RenderFull();
	void RenderSingle(cv::Point2i cell, bool forceSp = false);
	void UpdateStatus();
	void SetTextCell(cv::Point2i cell, char ch, bool deferRender=false);
	void SetCursor(cv::Point2i cell);
	virtual void DrawImage();
	virtual void ActiveCellSelected(cv::Point2i cell);
	virtual void RenderStatus();
};

