#include "TextGrid.h"
#include <iostream>
#include <fstream>

using namespace std;

TextGrid::TextGrid(int columns, int rows)
{
    m_Rows = rows;
    m_Columns = columns;
    NewText();
}

void TextGrid::NewText()
{
    m_PageText.clear();
    for (int i = 0; i < m_Rows; i++)
        m_PageText.push_back(string(m_Columns, ' '));
    m_Modified = false;
}


bool TextGrid::Load(std::string path)
{
    vector<string> text;
    ifstream file(path);
    string line;
    
    if (file.fail())
        goto error;
    
    while (std::getline(file, line)) {
        if (file.fail())
            goto error;
        if (line.length() < m_Columns)
            line += string(m_Columns - line.length(), ' ');
        text.push_back(line);
    }

    while (text.size() < m_Rows)
        text.push_back(string(m_Columns, ' '));
    
    m_PageText = text;
    m_Modified = false;
    return true;

error:
    NewText();
    return false;
}


bool TextGrid::Save(std::string path)
{
    ofstream file(path);

    if (file.fail())
        return false;

    for (string line : m_PageText) {
        if (file.fail()) {
            //TODO: Warn that data is now corrupted
            return false;
        }
        file << line << std::endl;
    }

    return true;
    
}


void TextGrid::SetCell(int cx, int cy, char ch)
{
    m_PageText.at(cy).at(cx) = ch;
    m_Modified = true;
}

char TextGrid::GetCell(int cx, int cy)
{
    return m_PageText.at(cy).at(cx);
}
