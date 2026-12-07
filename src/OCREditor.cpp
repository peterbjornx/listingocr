#include "OCREditor.h"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <sstream>
#include <iomanip>

using namespace std;
using namespace cv;

static std::string lrange(int a, int b) {
	std::string s(b - a, ' ');
	for (int i = 0; i < s.size(); i++)
		s[i] = a + i;
	return s;
}

OCREditor::OCREditor(std::string basePath, std::string name, int pageNum) :
	VIMLike(132, 60), m_ProjectName(name), m_BasePath(basePath)
{
	m_OCRGrid = nullptr;
	LoadPage(pageNum);
	AddCharset("Full", lrange(32,127));
	AddCharset("U+N", lrange(32, 97) + lrange(123, 127));
	AddCharset("No_", lrange(32, 95) + lrange(97, 127));
	AddCharset("U+N-_", lrange(32, 95) + lrange(123, 127));
	m_OCREngine = new NaiveOCR( this );
	SetCharset(0);
	RegisterCommands();
}

void OCREditor::SetCharset(int num)
{
	m_ActiveCharset = num;
	m_OCREngine->SetCharset(m_Charsets[num].Chars);
	if (! m_TextImage.empty())
		UpdateStatus();
}

void OCREditor::AddCharset(std::string name, std::string chars)
{
	OCRCharset cs;
	cs.Name = name;
	cs.Chars = chars;
	cs.Index = m_Charsets.size();
	m_Charsets.push_back(cs);
}

bool OCREditor::LoadPage(int num)
{
	int a = 1;
	PreprocessedImage preproc;
	m_TextGrid.Load(m_BasePath + "text_c/page_" + std::to_string(num) + ".txt");
	preproc.Image = imread(m_BasePath + "preproc/page_" + std::to_string(num) + ".png");
	m_PageNum = num;
	if (m_OCRGrid != nullptr) {
		a = m_OCRGrid->m_PenaltyScale;
		delete m_CharGrid;
		delete m_OCRGrid;
	}
	preproc.GridOffset = Point2d(0,0);
	m_OCRGrid = new OCRGrid(m_Columns, m_Rows, preproc, Point2d(-25, -15+-25));
	m_OCRGrid->m_PenaltyScale = a;
	SetData(new ScaledCroppedGrid(m_OCRGrid,6));
	return true;
}

bool OCREditor::SavePage()
{
	return m_TextGrid.Save(m_BasePath + "text_c/page_" + std::to_string(m_PageNum) + ".txt");
}

void OCREditor::RenderStatusExt()
{
	stringstream stream;
	VIMLike::RenderStatusExt();
	stream << m_ProjectName << ": Page " << setfill('0') << setw(4) << m_PageNum;
	DrawStatusText(Point2i(80, 0), m_StatusText, stream.str());
	stream = stringstream();
	DrawStatusText(Point2i(105, 0), m_StatusText, "CS: " + m_Charsets[m_ActiveCharset].Name);
	stream << "Dist. pen: " << setprecision(2) << m_OCRGrid->m_PenaltyScale;
	DrawStatusText(Point2i(60, 0), m_StatusText, stream.str());
}

void OCREditor::RegisterCommands()
{
	//VIMLike::RegisterCommands();
	RegisterCommand("page", "i", (VIMCommandCB)&OCREditor::CmdNavigate);
	RegisterCommand("w", "", (VIMCommandCB)&OCREditor::CmdSave);
	RegisterCommand("wq", "", (VIMCommandCB)&OCREditor::CmdSaveExit);
	RegisterCommand("tagload", "", (VIMCommandCB)&OCREditor::CmdLoadTags);
	RegisterCommand("tagsave", "", (VIMCommandCB)&OCREditor::CmdWriteTags);
	RegisterCommand("tagmake", "", (VIMCommandCB)&OCREditor::CmdCaptureTags);
}

void OCREditor::ActiveCellSelected(cv::Point2i cell)
{
	VIMLike::ActiveCellSelected(cell);
	m_OCRGrid->GetCellOCR(m_LetterCell, cell, 13);
	imshow("Lettercell", m_LetterCell);
}

void OCREditor::HandleEditCtrl(int k)
{
	VIMLike::HandleEditCtrl(k);
	switch (k ) {
	case '\t': MoveNext(DIR_RIGHT); break;
	case 0xff95: case 4: m_OCREngine->Run( false, false ); break;
	case 0xff97: case 6: m_OCREngine->Run( true, true ); break;
	case 0xff9a: case 7: m_OCREngine->Run(false, true); break;
	case 0x1a:
		m_TextGrid.m_PageText = m_PreOCR;
		RenderFull();
		break;
	}
}

void OCREditor::HandleCmdKey(int k)
{
	VIMLike::HandleCmdKey(k);
	switch (k & 0xFF) {
	case 't': CmdShowText(); break;
	case 'y': CmdShowRaw(); break;
	case 'n': CmdNavigate(vector<int>(1, m_PageNum + 1), vector<string>()); break;
	case 'b': CmdNavigate(vector<int>(1, m_PageNum - 1), vector<string>()); break;
	case '-': 
		m_OCRGrid->m_PenaltyScale *= 0.75;
		UpdateStatus();
		break;
	case '+':
		m_OCRGrid->m_PenaltyScale /= 0.75;
		UpdateStatus();
		break;
	case '[':
		CmdNextCS();
		break;
	}
}

void OCREditor::SetPreOCR()
{
	m_PreOCR = m_TextGrid.m_PageText;
}

void OCREditor::MoveNext(Direction dir)
{
	SetCursor(m_OCRGrid->FindNextNonempty(m_CursorPos, dir));
}

void OCREditor::CmdCaptureTags(std::vector<int>, std::vector<std::string>)
{
	SetStatusTip("Capturing tags");
	m_OCREngine->TagsFromImage();
	SetStatusTip("Captured tags");
}

void OCREditor::CmdWriteTags(std::vector<int>, std::vector<std::string>)
{
	SetStatusTip("Writing tags");
	m_OCREngine->TagsWriteOut();
	SetStatusTip("Wrote tags");
}

void OCREditor::CmdLoadTags(std::vector<int>, std::vector<std::string>)
{
	SetStatusTip("Loading tags");
	m_OCREngine->TagsLoadIn();
	SetStatusTip("Read tags");
}

void OCREditor::CmdSave(std::vector<int>, std::vector<std::string>)
{
	SavePage();
	SetStatusTip("Saved Page");
}

void OCREditor::CmdSaveExit(std::vector<int> p , std::vector<std::string> s)
{
	CmdSave(p, s);
	CmdExit(p, s);
}

void OCREditor::CmdNavigate(std::vector<int> p, std::vector<std::string> s)
{
	CmdSave(p, s);
	LoadPage(p[0]);
	RenderFull();
}

void OCREditor::CmdNextCS()
{
	SetCharset((m_ActiveCharset + 1) % m_Charsets.size());
}

void OCREditor::CmdShowText()
{
	DrawImage();
}

void OCREditor::CmdShowRaw()
{
	imshow(m_WndName, m_BaseImage);
}
