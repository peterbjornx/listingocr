#include "TextView.h"
#include <opencv2/imgproc.hpp>
#include <opencv2/freetype.hpp>

using namespace cv;
using namespace std;

void TextView::DrawImage() {}

void TextView::ActiveCellSelected(cv::Point2i cell) {}

void TextView::RenderStatus() {}

TextView::TextView(int columns, int rows) : m_TextGrid(columns, rows), m_Columns(columns), m_Rows(rows)
{
	m_StatusFontWeight = m_CellFontWeight * m_StatusScale;
	m_FreeType = cv::freetype::createFreeType2();
	m_FreeType->loadFontData("mnicmp.otf", 0);
}

void TextView::SetData(CharGrid* grid)
{
	m_CharGrid = grid;
	m_BaseImage = grid->m_GridImage;
}

void TextView::DrawCellRect(cv::Point2i cell, cv::Scalar color, int thick)
{
	rectangle(m_TextImage, m_CharGrid->CellRect(cell), color, thick);
}

void TextView::DrawStatusRect(cv::Point2i cell, int w, cv::Scalar color, int thick)
{
	cell *= m_StatusScale;
	w *= m_StatusScale;
	cell += Point2i(0, m_Rows);
	Rect rect = Rect(m_CharGrid->ToPixel(cell), m_CharGrid->ToPixel(cell + Point2i(w, 1)));
	rectangle(m_TextImage, rect, color, thick);
}

void TextView::DrawCellChar(cv::Point2i cell, cv::Scalar color, char ch)
{
	if (ch == ' ')
		return;
	Point2i b = m_CharGrid->ToPixel(cell);
	b += Point2i(0, (int)(0.1 * m_CharGrid->m_CellSize.width) + m_CellFontWeight - 2);
	m_FreeType->putText(m_TextImage, string(1, ch), b, m_CellFontWeight, m_CellText, -1, LINE_AA, true);
}

void TextView::DrawStatusText(cv::Point2i cell, cv::Scalar color, std::string text)
{
	Point2i b = m_CharGrid->ToPixel(cell * m_StatusScale + Point2i(0,m_Rows));
	b += Point2i(0, (int)(0.1 * m_CharGrid->m_CellSize.width)+ m_StatusFontWeight - 2);
	m_FreeType->putText(m_TextImage, text, b, m_StatusFontWeight, m_StatusText, -1, LINE_AA, true);
}


void TextView::RenderFull()
{
	m_BaseImage.copyTo(m_TextImage);
	for (int cy = 0; cy < m_Rows; cy++ )
		for (int cx = 0; cx < m_Columns; cx++) {
			char ch = m_TextGrid.GetCell(cx, cy);
			if (ch == ' ')
				continue;
			DrawCellRect(Point2i(cx, cy), m_GridBGN, -1);
		}
	for (int cy = 0; cy < m_Rows; cy++)
		for (int cx = 0; cx < m_Columns; cx++) {
			char ch = m_TextGrid.GetCell(cx, cy);
			if (ch == ' ')
				continue;
			DrawCellChar(Point2i(cx, cy), m_CellText, ch);
		}
	RenderStatus();
	DrawImage();
}

void TextView::RenderSingle(cv::Point2i cell, bool forceSp)
{
	Scalar bg = cell == m_CursorPos ? m_GridBGA : m_GridBGN;


	char ch = m_TextGrid.GetCell( cell.x, cell.y );
	if (ch != ' ' || forceSp) {
		DrawCellRect(cell, bg, -1);
		DrawCellChar(cell, m_CellText, ch);
	}
	else
		DrawCellRect(cell, bg, 1);
}

void TextView::UpdateStatus()
{
	RenderStatus();
	DrawImage();
}

void TextView::SetTextCell(cv::Point2i cell, char ch, bool deferRender)
{
	m_TextGrid.SetCell(cell.x, cell.y, ch);
	if (deferRender)
		return;
	RenderSingle(cell);
	DrawImage();
}

void TextView::SetCursor(cv::Point2i cell)
{
	if (cell.x >= m_Columns || cell.y >= m_Rows)
		return;
	Point2i oldCursor = m_CursorPos;
	m_CursorPos = cell;
	if (oldCursor != Point2i(-1, -1)) {
		RenderSingle(oldCursor);
	}
	if (cell != Point2i(-1, -1)) {
		RenderSingle(cell);
		ActiveCellSelected(cell);
	}
	UpdateStatus();
}


