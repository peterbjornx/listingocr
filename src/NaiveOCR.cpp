#include "NaiveOCR.h"
#include "OCREditor.h"
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <omp.h>

using namespace std;
using namespace cv;

NaiveOCR::NaiveOCR(OCREditor* editor)
{
	m_Editor = editor;
}

void NaiveOCR::CompressTags()
{
	m_Editor->SetStatusTip("Compressing tags...");
	for (auto &node : m_Tags) {
		node.second.MonoImage = Mat();
		cvtColor(node.second.Image, node.second.MonoImage, COLOR_RGB2GRAY);
	}
}

void NaiveOCR::AddTag(char ch, cv::Mat& image)
{
	OCRTag tag;
	tag.Char = ch;
	tag.Image = image;
	tag.MonoImage = Mat();
	m_Tags.insert({ ch, tag });
}

void NaiveOCR::SetCharset(std::string chars)
{
	m_Charset.clear();
	for (char c : chars) {
		if (m_Tags.count(c) == 0)
			continue;
		m_Charset.insert(c);
	}
}

void NaiveOCR::TagsFromImage()
{
	for (int x = 0; x < m_Editor->m_Columns; x++) {
		m_Editor->SetStatusTip("TagsCol: " + to_string(x));
		waitKey(1);//Make our window not freeze
		for (int y = 0; y < m_Editor->m_Rows; y++) {
			char ch = m_Editor->m_TextGrid.GetCell(x, y);
			if (ch == ' ')
				continue;
			Mat cellImg;
			m_Editor->m_OCRGrid->GetCellOCR(cellImg, Point2i(x, y));
			if (cellImg.empty() || sum(cellImg).val[0] == 0)
				continue;
			AddTag(ch, cellImg);
		}
	}
	CompressTags();
}

void NaiveOCR::TagsWriteOut()
{
}

void NaiveOCR::TagsLoadIn()
{
	int c = 0;
	for (int ch = 32; ch < 127; ch++) {
		for (int i = 0; i < 100; i++) {
			stringstream str;
			str << m_Editor->m_BasePath;
			str << "tags/" << setfill(' ') << setw(0) << ch;
			str << "/" << i << ".png";
			Mat image = imread(str.str());
			if (image.empty())
				break;
			AddTag(ch, image);
			c++;
		}
		cout << ch << endl;
	}
	CompressTags();
	m_Editor->SetStatusTip("Loaded " + to_string(c) + " tags");
}

void NaiveOCR::FindBest(cv::Mat image, int scaleFactor, int maxT, char &bestFit, double &bestScore)
{
	Mat monoImage;
	resize(image, monoImage, Size(), 1. / scaleFactor, 1. / scaleFactor, INTER_NEAREST);
	vector<pair<double, OCRTag>> tagsToTry;
	for (char ch : m_Charset) {

		auto range = m_Tags.equal_range( ch );
		int c = 0;
		for (auto i = range.first; i != range.second; ++i) {
			if (maxT != -1 && c++ > maxT)
				break;
			tagsToTry.push_back(make_pair( 0., i->second ));
		}
	}
	int cnt = tagsToTry.size();
#pragma omp parallel for
	for ( int i = 0; i < cnt; i++) {
		Mat tagScaled;
		Mat tagResult;
		double minS, maxS;
		resize(tagsToTry[i].second.MonoImage, tagScaled, Size(), 1. / scaleFactor, 1. / scaleFactor, INTER_NEAREST);
		matchTemplate(monoImage, tagScaled, tagResult, TM_CCOEFF_NORMED);
		minMaxLoc(tagResult, &minS, &maxS);
		tagsToTry[i].first = maxS;
	}
	bestFit = ' '; bestScore = 0;
	for (int i = 0; i < cnt; i++) {
		if (tagsToTry[i].first > bestScore) {
			bestScore = tagsToTry[i].first;
			bestFit = tagsToTry[i].second.Char;
		}
	}
}

void NaiveOCR::Run(bool stopAtSpace, bool overwrite)
{
	m_Editor->SetStatusTip("OCR...");
	m_Editor->SetPreOCR();
	while (m_Editor->m_CursorPos.x < m_Editor->m_Columns - 1) {
		Point2i cell = m_Editor->m_CursorPos;
		if (m_Editor->m_OCRGrid->IsCellEmpty(cell)) {
			if (stopAtSpace)
				break;
			m_Editor->MoveNext(DIR_RIGHT);
			continue;
		}
		if (m_Editor->m_TextGrid.GetCell(cell.x, cell.y) != ' ' && !overwrite) {
			m_Editor->MoveActive(DIR_RIGHT);
			continue;
		}
		char bestFit; double bestScore;
		FindBest(m_Editor->m_LetterCell, 3, 12, bestFit, bestScore);
		m_Editor->SetStatusTip("Letter: " + to_string(bestFit) + " " + to_string(bestScore));
		if (bestScore < 0.80) {
			FindBest(m_Editor->m_LetterCell, 3, -1, bestFit, bestScore);
			m_Editor->SetStatusTip("LetteR: " + to_string(bestFit) + " " + to_string(bestScore));
		}
		if (bestScore > 0.80)
			m_Editor->SetTextCell(cell, bestFit);
		m_Editor->MoveActive(DIR_RIGHT);
		waitKey(1);
	}
	m_Editor->SetStatusTip("OCR Done");
}
