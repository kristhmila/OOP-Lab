#include "SkinTable.h"

SkinTable::SkinTable(){
	setDefault();
}

SymbolStyle SkinTable::getStyle(VisualizationMode mode, DisplayKind kind) const{
	return styles[static_cast<int>(mode)][static_cast<int>(kind)];
}

void SkinTable::setStyle(VisualizationMode mode, DisplayKind kind, char symbol, const std::string& color){
	SymbolStyle style = { symbol, color };
	styles[static_cast<int>(mode)][static_cast<int>(kind)] = style;
}

void SkinTable::setDefault(){
	int m = 0;
	while (m < VISUALIZATION_MODES_COUNT){
		VisualizationMode mode = static_cast<VisualizationMode>(m);

		std::string enemyColor = COLOR_NONE;
		if (mode == VisualizationMode::HIGHLIGHT_ENEMIES){
			enemyColor = COLOR_RED;
		}

		std::string impassableColor = COLOR_NONE;
		if (mode == VisualizationMode::HIGHLIGHT_IMPASSABLE){
			impassableColor = COLOR_CYAN;
		}

		char statusSymbol = SYMBOL_FLOOR;
		std::string statusColor = COLOR_NONE;
		if (mode == VisualizationMode::HIGHLIGHT_STATUS_CELLS){
			statusSymbol = SYMBOL_STATUS_CELL;
			statusColor = COLOR_YELLOW;
		}

		setStyle(mode, DisplayKind::PLAYER, SYMBOL_PLAYER, COLOR_NONE);
		setStyle(mode, DisplayKind::ENEMY, SYMBOL_ENEMY, enemyColor);
		setStyle(mode, DisplayKind::FRIEND, SYMBOL_FRIEND, COLOR_NONE);
		setStyle(mode, DisplayKind::FACTORY, SYMBOL_FACTORY, impassableColor);
		setStyle(mode, DisplayKind::WALL, SYMBOL_WALL, impassableColor);
		setStyle(mode, DisplayKind::STATUS_CELL, statusSymbol, statusColor);
		setStyle(mode, DisplayKind::FLOOR, SYMBOL_FLOOR, COLOR_NONE);

		m += 1;
	}
}