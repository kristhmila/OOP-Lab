#ifndef CONST_H
#define CONST_H
#include <string>

const int MIN_FIELD_SIZE = 3;
const int MAX_FIELD_SIZE = 50;
const int DEFAULT_COST_TO_REACH = 1;

const int MAX_ROBOTS = 100;

const int START_RANK = 1;
const int START_EXPERIENCE = 0;
const int START_SPEED = 1;
const int START_X = 0;
const int START_Y = 0;

const int ATTACK_ENERGY_COST = 10;
const int EXP_FOR_KILL = 20;
const int HEAL_ON_INTERACT = 10;

const int RANK_UP_HEALTH = 10;
const int RANK_UP_ENERGY = 5;
const int RANK_UP_ATTACK = 2;
const int RANK_UP_EXP_STEP = 20;

const int FACTORY_SIZE = 2;
const int FACTORY_DEFAULT_INTERVAL = 5;
const int SPAWN_ENEMY_HEALTH = 40;
const int SPAWN_ENEMY_ENERGY = 20;
const int SPAWN_ENEMY_EXP_TO_RANK = 100;
const int SPAWN_ENEMY_ATTACK = 8;

const char SYMBOL_PLAYER = 'P';
const char SYMBOL_ENEMY = 'E';
const char SYMBOL_FRIEND = 'F';
const char SYMBOL_FACTORY = 'X';
const char SYMBOL_WALL = '#';
const char SYMBOL_FLOOR = '.';

const char KEY_UP = 'w';
const char KEY_DOWN = 's';
const char KEY_LEFT = 'a';
const char KEY_RIGHT = 'd';

const int FIELD_WIDTH = 8;
const int FIELD_HEIGHT = 8;
const int WALL_1_X = 2;
const int WALL_1_Y = 2;
const int WALL_2_X = 3;
const int WALL_2_Y = 3;
const int EXPENSIVE_CELL_X = 4;
const int EXPENSIVE_CELL_Y = 0;
const int EXPENSIVE_CELL_COST = 3;

const int PLAYER_INDEX = 0;
const int PLAYER_HEALTH = 100;
const int PLAYER_ENERGY = 50;
const int PLAYER_EXP_TO_RANK = 30;
const int PLAYER_ATTACK = 15;
const int PLAYER_SPEED = 2;
const int PLAYER_START_X = 0;
const int PLAYER_START_Y = 0;

const int ENEMY_HEALTH = 40;
const int ENEMY_ENERGY = 20;
const int ENEMY_EXP_TO_RANK = 100;
const int ENEMY_ATTACK = 8;
const int ENEMY_START_X = 5;
const int ENEMY_START_Y = 5;

const int FRIEND_HEALTH = 60;
const int FRIEND_ENERGY = 30;
const int FRIEND_EXP_TO_RANK = 40;
const int FRIEND_ATTACK = 5;
const int FRIEND_START_X = 3;
const int FRIEND_START_Y = 1;

const int FACTORY_START_X = 0;
const int FACTORY_START_Y = 6;
const int FACTORY_START_INTERVAL = 8;
const int ENERGY_RESTORE_PER_TURN = 5;

const int ABILITY_TYPES_COUNT = 4;

const int AROUND_STRIKE_COST = 15;
const int AROUND_STRIKE_DAMAGE = 10;
const int AROUND_STRIKE_RADIUS = 1;
const int AROUND_STRIKE_RADIUS_UPGRADE = 1;

const int LONG_STRIKE_COST = 20;
const int LONG_STRIKE_DAMAGE = 25;
const int LONG_STRIKE_RADIUS = 3;
const int LONG_STRIKE_DAMAGE_UPGRADE = 10;

const int HEAL_ABILITY_COST = 15;
const int HEAL_ABILITY_POWER = 30;
const int HEAL_ABILITY_UPGRADE = 15;

const int TELEPORT_COST = 20;
const int TELEPORT_RADIUS = 5;
const int TELEPORT_COST_UPGRADE = 5;
const int TELEPORT_MIN_COST = 5;

const char KEY_ABILITY_1 = '1';
const char KEY_ABILITY_2 = '2';
const char KEY_ABILITY_3 = '3';
const char KEY_ABILITY_4 = '4';
const char KEY_END_TURN = 'x';
const int NO_ABILITY = -1;
const int MAX_ABILITIES = ABILITY_TYPES_COUNT;

const int ENEMY_ABILITY_VARIANTS = 2;

const int STATUS_TYPES_COUNT = 4;
const int MAX_STATUSES = STATUS_TYPES_COUNT;
const int NOT_FOUND = -1;
const int SLOW_DEFAULT_TURNS = 1;
const int BURN_DEFAULT_TURNS = 3;
const int BURN_DAMAGE_PER_TURN = 5;
const int SHIELD_DEFAULT_SIZE = 20;

const int MAX_CELL_STATUSES = 2;
const int CELL_CHANCE_TWO_STATUSES = 8;
const int CELL_CHANCE_ONE_STATUS = 22;
const int PERCENT_MAX = 100;
const char SYMBOL_STATUS_CELL = '?';

const int LONG_STRIKE_BURN_TURNS = 3;

const int VISUALIZATION_MODES_COUNT = 4;
const char KEY_SWITCH_MODE = 'v';

const std::string COLOR_NONE = "";
const std::string COLOR_RESET = "\033[0m";
const std::string COLOR_RED = "\033[31m";
const std::string COLOR_YELLOW = "\033[33m";
const std::string COLOR_CYAN = "\033[36m";

const int COMMANDS_COUNT = 13;
const char KEY_SAVE = 'k';
const char KEY_LOAD = 'l';
const char KEY_MENU = 'm';
const std::string CONTROLS_FILE = "controls.txt";

const char DEFAULT_KEYS[COMMANDS_COUNT] = {
	KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_END_TURN,
	KEY_ABILITY_1, KEY_ABILITY_2, KEY_ABILITY_3, KEY_ABILITY_4,
	KEY_SWITCH_MODE, KEY_SAVE, KEY_LOAD, KEY_MENU
};

const std::string COMMAND_NAMES[COMMANDS_COUNT] = {
	"MOVE_UP", "MOVE_DOWN", "MOVE_LEFT", "MOVE_RIGHT", "END_TURN",
	"ABILITY_1", "ABILITY_2", "ABILITY_3", "ABILITY_4",
	"SWITCH_VIEW", "SAVE", "LOAD", "MENU"
};

const std::string COMMAND_LABELS[COMMANDS_COUNT] = {
	"up", "down", "left", "right", "end turn",
	"ability 1", "ability 2", "ability 3", "ability 4",
	"view", "save", "load", "menu"
};

const std::string LEVELS_FILE = "levels.txt";
const int FACTORY_OFF_FIELD = -10;
const int MAX_FILE_RANK = 50;
const int RANDOM_MAX_FIELD_SIZE = 12;
const int RANDOM_SIZE_GROWTH_LEVELS = 2;
const int RANDOM_WALLS_BASE = 4;
const int RANDOM_WALLS_GROWTH_LEVELS = 2;
const int RANDOM_EXPENSIVE_CELLS = 3;
const int RANDOM_EXPENSIVE_COST = 2;
const int RANDOM_ENEMIES_BASE = 1;
const int RANDOM_ENEMIES_GROWTH_LEVELS = 2;
const int RANDOM_MAX_ENEMIES = 6;
const int RANDOM_MIN_ENEMY_DISTANCE = 3;
const int RANDOM_FACTORY_MIN_INTERVAL = 3;
const int RANDOM_PLACE_ATTEMPTS = 100;
const int LEVEL_STATUS_STEP = 3;
const int LEVEL_STATUS_MAX_EXTRA = 25;

const std::string STATUS_NAMES[STATUS_TYPES_COUNT] = { "SLOW", "OVERLOAD", "BURN", "SHIELD" };
const std::string ABILITY_NAMES[ABILITY_TYPES_COUNT] = { "AROUND_STRIKE", "LONG_STRIKE", "HEAL", "TELEPORT" };

const int MENU_CHOICES_COUNT = 3;

const std::string SAVE_FILE = "savegame.txt";
const std::string SAVE_HEADER = "ROBOTSAVE";
const int SAVE_VERSION = 1;
const int MAX_LEVEL_NUMBER = 100000;
const int MAX_STAT_VALUE = 100000;
const int MAX_UPGRADES = 50;
const std::string ROBOT_TYPE_NAMES[2] = { "FRIEND", "ENEMY" };

const std::string SKIN_FILE = "skin.txt";
const int DISPLAY_KINDS_COUNT = 7;
const int COLORS_COUNT = 8;

const std::string COLOR_GREEN = "\033[32m";
const std::string COLOR_BLUE = "\033[34m";
const std::string COLOR_MAGENTA = "\033[35m";
const std::string COLOR_WHITE = "\033[37m";

const std::string MODE_NAMES[VISUALIZATION_MODES_COUNT] = {
	"STANDARD", "HIGHLIGHT_ENEMIES", "HIGHLIGHT_IMPASSABLE", "HIGHLIGHT_STATUS_CELLS"
};

const std::string DISPLAY_KIND_NAMES[DISPLAY_KINDS_COUNT] = {
	"PLAYER", "ENEMY", "FRIEND", "FACTORY", "WALL", "STATUS_CELL", "FLOOR"
};

const std::string COLOR_NAMES[COLORS_COUNT] = {
	"NONE", "RED", "GREEN", "YELLOW", "BLUE", "MAGENTA", "CYAN", "WHITE"
};

const std::string COLOR_CODES[COLORS_COUNT] = {
	COLOR_NONE, COLOR_RED, COLOR_GREEN, COLOR_YELLOW, COLOR_BLUE, COLOR_MAGENTA, COLOR_CYAN, COLOR_WHITE
};
#endif