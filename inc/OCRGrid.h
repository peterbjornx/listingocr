#pragma once

#include "CharGrid.h"

class OCRGrid : public CharGrid
{
	
public:
	cv::Mat m_GrayImage;
	int m_PenaltyScale = 1;
	int m_BlackThreshold;
	int m_WindowShiftMax = 20;
	int m_WindowBorder = 2;

	OCRGrid(int columns, int rows, PreprocessedImage image, cv::Point2d gridOffset = cv::Point2d(-5, -5));
	OCRGrid(int columns, int rows);
	bool IsCellEmpty(cv::Point2i cell);
	cv::Point2i FindNextNonempty(cv::Point2i, Direction dir);

	void GetCellGray(cv::Mat& out, cv::Point2i cell, cv::Point2i off = cv::Point2i(0, 0), cv::Point2i sizeOffset = cv::Point2i(0, 0));
	void GetCellOCR(cv::Mat& out, cv::Point2i cell, int ES=0);
};

