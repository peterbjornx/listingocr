#pragma once

#include <opencv2/core.hpp>

enum Direction
{
	DIR_UP = 0,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
};

struct PreprocessedImage
{
	cv::Mat      Image;
	cv::Point2d  GridOffset;
};

class CharGrid
{
public:
	cv::Mat     m_GridImage;
	cv::Point2d m_GridOffset;
	cv::Size2d  m_CellSize;
	int         m_Rows;
	int         m_Columns;

	CharGrid(int columns, int rows, PreprocessedImage image, cv::Point2d gridOffset = cv::Point2d(-5, -5));

	CharGrid(int columns, int rows);

	virtual cv::Point2i ToPixel(cv::Point2i cell );

	virtual cv::Point2i ToCell(cv::Point2i pixel);

	virtual cv::Rect   CellRect(cv::Point2i cell);

	virtual cv::Point2i MoveCoord(cv::Point2i cell, Direction dir = DIR_RIGHT);

	virtual void GetCell(cv::Mat& out, cv::Point2i cell, cv::Point2i off = cv::Point2i(0, 0), cv::Point2i sizeOffset = cv::Point2i(0, 0));
};

class ScaledCroppedGrid : public CharGrid
{
public:
	double m_TextScale;
	CharGrid *m_Wrap;
	ScaledCroppedGrid(CharGrid* wrap, double scale);

	cv::Point2i ToPixel(cv::Point2i cell) override;

	cv::Point2i ToCell(cv::Point2i pixel) override;
};

