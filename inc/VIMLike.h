#pragma once

#include "TextView.h"
#include <unordered_map>

enum VIMEditMode {
	MODE_CMD = 0,
	MODE_EDIT,
	MODE_PROMPT
};

class VIMLike;

typedef void (VIMLike::* VIMCommandCB)(std::vector<int> intArgs, std::vector<std::string> stringArgs);

struct VIMCommand {
	std::string Name;
	std::string Signature;
	VIMCommandCB Callback;
};

class VIMLike : public TextView {
private:
	std::string m_StatusTip;
	std::string m_PromptInput;
	VIMEditMode m_EditMode;
	std::unordered_map<std::string, VIMCommand> m_CommandMap;
protected:
	std::string m_WndName;
	bool        m_IsRunning;

public:
	VIMLike(CharGrid *grid, int cols, int rows);
	VIMLike(int cols, int rows);

	virtual void RenderStatusExt();

	void RenderStatus() override;

	void HandlePromptCmd(std::string cmd);

	void SetPromptInput(std::string input);

	void SetMode(VIMEditMode mode);

	void SetStatusTip(std::string tip);

	void EnterPromptMode();

	void CmdExit(std::vector<int>, std::vector<std::string>);

	virtual void RegisterCommands();

	void RegisterCommand(std::string cmd, std::string signature, VIMCommandCB cb);

	void DrawImage() override;

	void MoveActive(Direction dir);

	virtual void HandleEditCtrl(int key);

	virtual void HandleCmdKey(int key);

	void MouseCB(int event,cv::Point2i pos, int flags);

	void Show();

	void HandleKey(int key);


};

