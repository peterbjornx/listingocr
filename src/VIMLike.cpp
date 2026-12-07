#include "VIMLike.h"
#include <sstream>
#include <iomanip>
#include <cassert>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

VIMLike::VIMLike(CharGrid *grid, int cols, int rows) : TextView( cols, rows )
{
	SetData(grid);
	m_PromptInput = "";
	m_EditMode = MODE_CMD;
	m_StatusTip = "";
	m_WndName = "VIMLike";
	m_IsRunning = false;
	RegisterCommands();
}

VIMLike::VIMLike(int cols, int rows) : TextView(cols, rows)
{
	m_PromptInput = "";
	m_EditMode = MODE_CMD;
	m_StatusTip = "";
	m_WndName = "VIMLike";
	m_IsRunning = false;
	RegisterCommands();
}

void VIMLike::RenderStatusExt() {}


static const char* const MODE_TEXT[3] = { "< Command >","<  Edit   >","<  Prompt >" };

void VIMLike::RenderStatus()
{
	DrawStatusRect(Point2i(0, 0), m_Columns, m_StatusBG, -1);
	if (m_EditMode == MODE_PROMPT) {
		DrawStatusText(Point2i(0, 0), m_StatusText, ":" + m_PromptInput);
	}
	else {
		if (!m_StatusTip.empty())
			DrawStatusText(Point2i(20, 0), m_StatusText, m_StatusTip);
		DrawStatusText(Point2i(0, 0), m_StatusText, MODE_TEXT[m_EditMode]);
	}
	if (m_CursorPos != Point2i(-1, -1)) {
		stringstream stream;
		stream <<  "Row " << setfill('0') << setw(3) << (m_CursorPos.y+1);
		stream << " Col " << setfill('0') << setw(3) << (m_CursorPos.x+1);
		DrawStatusText(Point2i(115, 0), m_StatusText, stream.str());
	}
	RenderStatusExt();
}

void VIMLike::HandlePromptCmd(std::string cmd)
{
	stringstream cmdStream(cmd);
	string segment, cmdWord;
	vector<int> intArgs;
	vector<string> stringArgs;

	if (cmd.empty())
		return;

	SetStatusTip("C: " + cmd);
	getline(cmdStream, cmdWord, ' ');

	auto cmdPair = m_CommandMap.find(cmdWord);
	if (cmdPair == m_CommandMap.end()) {
		SetStatusTip("Unknown command: " + cmdWord);
		return;
	}

	auto &cmdObj = cmdPair->second;
	for (char c : cmdObj.Signature) {
		if ((!getline(cmdStream, segment, ' ')) || segment.empty()) {
			SetStatusTip("Insufficient arguments for " + cmdWord);
			return;
		}
		if (c == 'i') {
			intArgs.push_back(stoi(segment));
		}
		else if (c == 's')
			stringArgs.push_back(segment);
		else
			assert(!"bad par type!");
	}
	(*this.*(cmdObj.Callback))(intArgs, stringArgs);
}

void VIMLike::SetPromptInput(std::string input)
{
	m_PromptInput = input;
	UpdateStatus();
}

void VIMLike::SetMode(VIMEditMode mode)
{
	m_EditMode = mode;
	m_StatusTip.erase();
	UpdateStatus();
}

void VIMLike::SetStatusTip(std::string tip)
{
	m_StatusTip = tip;
	UpdateStatus();
}

void VIMLike::EnterPromptMode() {
	m_PromptInput.erase();
	SetMode(MODE_PROMPT);
}

void VIMLike::CmdExit(std::vector<int>, std::vector<std::string>) {
	m_IsRunning = false;
	//TODO: Save?
}

void VIMLike::RegisterCommands()
{
	RegisterCommand("q", "", &VIMLike::CmdExit);
}

void VIMLike::RegisterCommand(std::string cmd, std::string signature, VIMCommandCB cb)
{
	VIMCommand cmdObj;
	cmdObj.Name = cmd;
	cmdObj.Signature = signature;
	cmdObj.Callback = cb;
	m_CommandMap[cmd] = cmdObj;
}

void VIMLike::DrawImage()
{
	imshow(m_WndName, m_TextImage);
}

void VIMLike::MoveActive(Direction dir) {
	SetCursor(m_CharGrid->MoveCoord(m_CursorPos, dir));
}

void VIMLike::HandleEditCtrl( int key ) {}
void VIMLike::HandleCmdKey(int key) {}

void VIMLike::MouseCB(int event, cv::Point2i pos, int flags) {
	if (event == EVENT_LBUTTONDOWN) {
		SetCursor(m_CharGrid->ToCell(pos));
		SetMode(MODE_EDIT);
	}
}
static void xMouseCB(int event, int x, int y, int flags, void* userdata) {
	VIMLike* t = (VIMLike*) userdata;
	t->MouseCB(event, Point2i(x, y), flags);
}

void VIMLike::Show() {
	RenderFull();
	setMouseCallback(m_WndName, xMouseCB, (void*)this);
	m_IsRunning = true;
	while (m_IsRunning) {
		int k = waitKeyEx(0);
		HandleKey(k);
	}
	destroyAllWindows();
}

void VIMLike::HandleKey(int k) {
	char cc = k & 0xFF;
	if (m_EditMode == MODE_PROMPT) {
		switch (cc) {
		case 27: SetMode(MODE_CMD); return;
		case 8:
			SetPromptInput(m_PromptInput.substr(0, m_PromptInput.length() - 1));
			return;
		case 13:
			HandlePromptCmd(m_PromptInput);
			SetMode(MODE_CMD);
			return;
		default:
			if (cc < 32)
				return;
			SetPromptInput(m_PromptInput + (char)cc);
			return;
		}
	}
	else if (m_EditMode == MODE_EDIT && m_CursorPos != Point2i(-1, -1)) {
		switch (k) {
		case 0xff51: case 0x250000: MoveActive(DIR_LEFT); return;
		case 0xff52: case 0x260000: MoveActive(DIR_UP); return;
		case 0xff53: case 0x270000: MoveActive(DIR_RIGHT); return;
		case 0xff54: case 0x280000: MoveActive(DIR_DOWN); return;

		default:;
		}
		printf("%x\n",k);
		switch (cc) {
		case 27:SetCursor(Point2i(-1, -1)); SetMode(MODE_CMD); return;
		case 8: 
			if (m_CursorPos.x == 0)
				return;
			MoveActive(DIR_LEFT);
			SetTextCell(m_CursorPos, ' ', true);
			RenderFull();
			return;
		default:;
		}
		if (cc < 32 || k > 0xFF00)
			HandleEditCtrl(k);
		else {
			SetTextCell(m_CursorPos, cc);
			MoveActive(DIR_RIGHT);
		}
	}
	else if (m_EditMode == MODE_CMD) {
		if (cc == ':') {
			EnterPromptMode();
			return;
		}
		HandleCmdKey(k);
	}
}


