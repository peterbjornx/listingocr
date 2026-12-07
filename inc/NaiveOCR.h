#pragma once
#include <string>
#include <opencv2/core.hpp>
#include <map>
#include <set>

class OCREditor;

struct OCRTag {
	char    Char;
	cv::Mat Image;
	cv::Mat MonoImage;
};

class NaiveOCR
{
private:
	OCREditor* m_Editor;
	std::multimap<char, OCRTag> m_Tags;
	std::set<char> m_Charset;

public:
	NaiveOCR(OCREditor* editor);
	void CompressTags();
	void AddTag(char ch, cv::Mat& image);
	void FindBest(cv::Mat image, int scaleFactor, int maxT, char& bestFit, double& bestScore);
	void SetCharset(std::string chars);
	void TagsFromImage();
	void TagsWriteOut();
	void TagsLoadIn();
	void Run(bool stopAtSpace, bool overwrite);
};

