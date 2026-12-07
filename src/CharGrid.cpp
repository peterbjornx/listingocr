#include "CharGrid.h"
#include <opencv2/imgproc.hpp>

using namespace cv;

CharGrid::CharGrid(int columns, int rows, PreprocessedImage image, Point2d gridOffset) : CharGrid(columns, rows)
{
	m_GridOffset = image.GridOffset - gridOffset;
	m_GridImage = image.Image;
}

CharGrid::CharGrid(int columns, int rows)
{
	//TODO: Config file for these
	m_CellSize = Size2d(59.8, 97.1);
	m_Rows = rows;
	m_Columns = columns;
	m_GridOffset = Point2d();
	m_GridImage = Mat(Size(ToPixel(Point2i( m_Columns, m_Rows + 2))),CV_8UC3,Scalar(200,200,200));
}

Point2i CharGrid::ToPixel(Point2i cell)
{
	Point2d base( cell.x * m_CellSize.width, cell.y * m_CellSize.height );
	return Point2i( base + m_GridOffset );
}

Point2i CharGrid::ToCell(Point2i pixel)
{
	Point2d ipt = Point2d(pixel) - m_GridOffset;
	return Point2i((int)(ipt.x / m_CellSize.width), (int)(ipt.y / m_CellSize.height));
}

cv::Rect CharGrid::CellRect(cv::Point2i cell)
{
	return Rect(this->ToPixel(cell), this->ToPixel(cell + Point2i(1, 1)));
}

Point2i CharGrid::MoveCoord(Point2i cell, Direction dir)
{
	switch (dir) {
	case DIR_RIGHT:
		cell.x++;
		if (cell.x == m_Columns) {
			cell.x = 0;
			cell.y++;
		}
		if (cell.y == m_Rows)
			return Point2i(0, 0);
		return cell;
	case DIR_LEFT:
		if (cell.x == 0) {
			cell.x = m_Columns - 1;
			cell.y--;
			if (cell.y == -1)
				return Point2i(0, 0);
		}
		else
			cell.x--;
		return cell;
	case DIR_UP:
		if (cell.y != 0)
			cell.y--;
		return cell;
	case DIR_DOWN:
		if (cell.y != m_Rows - 1)
			cell.y++;
		return cell;

	}
	return cell;
}

void CharGrid::GetCell(cv::Mat& out, cv::Point2i cell, cv::Point2i off, cv::Point2i sizeOffset)
{
	Point2i begin = ToPixel(cell);
	Point2i end = ToPixel(cell + Point2i(1, 1));
	begin += off;
	end += off + sizeOffset;
	out = m_GridImage(Rect(begin, end));
}

ScaledCroppedGrid::ScaledCroppedGrid(CharGrid* wrap, double scale) : CharGrid(wrap->m_Columns, wrap->m_Rows), m_Wrap( wrap )
{
	m_Rows = wrap->m_Rows;
	m_Columns = wrap->m_Columns;
	m_GridOffset = Point2i(0, 0);
	m_TextScale = 6;
	m_CellSize = wrap->m_CellSize / m_TextScale;
	Point2i start = wrap->ToPixel(Point2i(0, 0));
	Point2i end = wrap->ToPixel(Point2i(m_Columns, m_Rows + 2));
	if (end.x > wrap->m_GridImage.cols)
		end.x = wrap->m_GridImage.cols;
	Mat cropImage = wrap->m_GridImage(Rect(start, end));
	resize(cropImage, m_GridImage, Size(), 1/m_TextScale, 1 / m_TextScale);
}

Point2i ScaledCroppedGrid::ToPixel(Point2i cell)
{
	Point2d pt = Point2d(m_Wrap->ToPixel(cell)) - m_Wrap->m_GridOffset;
	return Point2i(pt) / m_TextScale;
}

Point2i ScaledCroppedGrid::ToCell(Point2i pixel)
{
	return m_Wrap->ToCell( Point2i(Point2d(pixel) * m_TextScale + m_Wrap->m_GridOffset) );
}
