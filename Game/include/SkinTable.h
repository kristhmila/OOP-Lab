#ifndef SKINTABLE_H
#define SKINTABLE_H

#include <string>
#include "SymbolStyle.h"
#include "DisplayKind.h"
#include "VisualizationMode.h"
#include "Const.h"

class SkinTable{
public:
	SkinTable();

	void setDefault();
	SymbolStyle getStyle(VisualizationMode mode, DisplayKind kind) const;
	void setStyle(VisualizationMode mode, DisplayKind kind, char symbol, const std::string& color);

private:
	SymbolStyle styles[VISUALIZATION_MODES_COUNT][DISPLAY_KINDS_COUNT];
};

#endif