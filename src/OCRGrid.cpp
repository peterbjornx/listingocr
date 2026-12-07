#include "OCRGrid.h"
#include <opencv2/imgproc.hpp>
#include <omp.h>
using namespace cv;
using namespace std;

static int testBound(Mat img, int bw, int bth)
{
	int score = 0;
	int w = img.cols;
	int h = img.rows;
	cv::Mat mask = cv::Mat::zeros(h, w, CV_8U); // all 0
	mask(Rect(bw,bw,w - bw - 1, h - bw - 1)) = 255;
	cv::Mat mask2 = cv::Mat::zeros(h, w, CV_8U); // all 0
	cv::Mat ith = (img < bth);
	ith.copyTo(mask2, mask < 1);
	return countNonZero(mask2);
}

OCRGrid::OCRGrid(int columns, int rows, PreprocessedImage image, Point2d gridOffset)
	: CharGrid( columns, rows, image, gridOffset )
{
	double min, max;
	minMaxIdx(m_GridImage, &min, &max);
	m_BlackThreshold = max / 2;
	cvtColor(m_GridImage, m_GrayImage, COLOR_RGB2GRAY);
}

OCRGrid::OCRGrid(int columns, int rows) : CharGrid( columns, rows )
{
}

bool OCRGrid::IsCellEmpty(cv::Point2i cell)
{
	Mat cellImg;
	GetCellGray(cellImg, cell);
	return countNonZero( cellImg < m_BlackThreshold ) < int(m_CellSize.width * 1.5);
}

Point2i OCRGrid::FindNextNonempty(Point2i cell, Direction dir)
{
	for ( ;; ) {
		Point2i nc = MoveCoord(cell, dir);
		if (nc == cell)
			break;
		else
			cell = nc;
		if (!IsCellEmpty(cell))
			break;
	}
	return cell;
}

void OCRGrid::GetCellGray(cv::Mat& out, cv::Point2i cell, cv::Point2i off, cv::Point2i sizeOffset)
{
	Point2i begin = ToPixel(cell);
	Point2i end = ToPixel(cell + Point2i(1, 1));
	begin += off;
	end += off + sizeOffset;
	if (begin.x <= 0)
		begin.x = 0;
	if (begin.y <= 0)
		begin.y = 0;
	if (end.x > m_GrayImage.cols)
		end.x = m_GrayImage.cols;
	if (end.y > m_GrayImage.rows)
		end.y = m_GrayImage.rows;


	out = m_GrayImage(Rect(begin, end));
}

void OCRGrid::GetCellOCR(cv::Mat& out, Point2i cell, int ES)
{
	int mb = 12342334;
	Point2i mo(-1, -1);
	vector<pair<int, Point2i>> toTry;
	for ( int xo = -m_WindowShiftMax; xo < m_WindowShiftMax; xo++ )
		for (int yo = -m_WindowShiftMax; yo < m_WindowShiftMax; yo++) {
			Point2i off(xo, yo);
			toTry.push_back({ 0,off });
		}
	int cnt = toTry.size();
#pragma omp parallel for
	for ( int i = 0; i < cnt; i++) {
		Mat testImg;
		GetCellGray(testImg, cell, toTry[i].second);
		double penalty = cell.dot(cell);
		int bt = testBound(testImg, m_WindowBorder, m_BlackThreshold);
		bt += penalty * m_PenaltyScale * m_PenaltyScale;
		toTry[i].first = bt;
	}
	for (int i = 0; i < cnt; i++) {
		if (toTry[i].first < mb) {
			mb = toTry[i].first;
			mo = toTry[i].second;
		}
		if (toTry[i].first == 0)
			break;
	}
	Point2i ESv(ES, ES);
	GetCellGray(out, cell, mo - ESv, ESv * 2);
}
