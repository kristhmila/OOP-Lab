#include "FileSkin.h"
#include "Const.h"
#include <fstream>
#include <sstream>

static int findName(const std::string names[], int count, const std::string& word){
	int i = 0;
	while (i < count){
		if (names[i] == word){
			return i;
		}
		i += 1;
	}
	return NOT_FOUND;
}

bool FileSkin::fail(SkinTable& table, std::string& errorText, const std::string& text){
	table.setDefault();
	errorText = text;
	return false;
}

bool FileSkin::load(SkinTable& table, std::string& errorText){
	table.setDefault();

	std::ifstream file(SKIN_FILE);
	if (file.is_open() == false){
		return fail(table, errorText, "file " + SKIN_FILE + " not found");
	}

	bool seen[VISUALIZATION_MODES_COUNT][DISPLAY_KINDS_COUNT];
	int m = 0;
	while (m < VISUALIZATION_MODES_COUNT){
		int k = 0;
		while (k < DISPLAY_KINDS_COUNT){
			seen[m][k] = false;
			k += 1;
		}
		m += 1;
	}

	std::string line;
	while (std::getline(file, line)){
		std::istringstream parts(line);
		std::string modeName;
		std::string kindName;
		std::string symbolText;
		std::string colorName;

		if (!(parts >> modeName) || modeName[0] == '#'){
			continue;
		}
		if (!(parts >> kindName >> symbolText >> colorName)){
			return fail(table, errorText, "bad line: " + line);
		}
		if (symbolText.size() != 1 || symbolText[0] <= ' ' || symbolText[0] > '~'){
			return fail(table, errorText, "the symbol must be one visible character: " + line);
		}

		int modeIndex = findName(MODE_NAMES, VISUALIZATION_MODES_COUNT, modeName);
		int kindIndex = findName(DISPLAY_KIND_NAMES, DISPLAY_KINDS_COUNT, kindName);
		int colorIndex = findName(COLOR_NAMES, COLORS_COUNT, colorName);
		if (modeIndex == NOT_FOUND || kindIndex == NOT_FOUND || colorIndex == NOT_FOUND){
			return fail(table, errorText, "unknown mode, object or color: " + line);
		}

		if (seen[modeIndex][kindIndex]){
			return fail(table, errorText, "this entry is repeated: " + line);
		}
		seen[modeIndex][kindIndex] = true;

		table.setStyle(static_cast<VisualizationMode>(modeIndex), static_cast<DisplayKind>(kindIndex), symbolText[0], COLOR_CODES[colorIndex]);
	}

	return true;
}