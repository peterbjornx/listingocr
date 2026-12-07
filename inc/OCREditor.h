#pragma once

#include "VIMLike.h"
#include "OCRGrid.h"
#include "NaiveOCR.h"

struct OCRCharset {
	int         Index;
	std::string Name;
	std::string Chars;
};

class OCREditor : public VIMLike
{

public:
	std::string m_ProjectName;
	int         m_PageNum;
	std::string m_BasePath;
	OCRGrid    *m_OCRGrid;
	std::vector<std::string> m_PreOCR;
	std::vector<OCRCharset> m_Charsets;
	int         m_ActiveCharset = 0;
	cv::Mat     m_LetterCell;
	NaiveOCR   *m_OCREngine;

	OCREditor(std::string basePath, std::string name, int pageNum = 1);

	void SetCharset(int num);
	void AddCharset(std::string name, std::string chars);
	bool LoadPage(int num);
	bool SavePage();
	void RenderStatusExt() override;
	void RegisterCommands() override;
	void ActiveCellSelected(cv::Point2i) override;
	void HandleEditCtrl(int k) override;
	void HandleCmdKey(int k) override;
	void SetPreOCR();
	void MoveNext(Direction dir);
	void CmdCaptureTags(std::vector<int>, std::vector<std::string>);
	void CmdWriteTags(std::vector<int>, std::vector<std::string>);
	void CmdLoadTags(std::vector<int>, std::vector<std::string>);
	void CmdSave(std::vector<int>, std::vector<std::string>);
	void CmdSaveExit(std::vector<int>, std::vector<std::string>);
	void CmdNavigate(std::vector<int>, std::vector<std::string>);
	void CmdNextCS();
	void CmdShowText();
	void CmdShowRaw();

};

