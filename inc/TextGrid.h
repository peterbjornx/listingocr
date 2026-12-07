#pragma once

#include <string>
#include <vector>

class TextGrid
{
public:
	TextGrid(int columns, int rows);

	std::vector<std::string> m_PageText;
	std::string m_PagePath;
	int m_Rows;
	int m_Columns;
	bool m_Modified;
	void NewText();
	bool Load(std::string path);
	bool Save(std::string path);
	bool Save() { Save(m_PagePath); };
	void SetCell(int cx, int cy, char ch);
	char GetCell(int cx, int cy);
};

