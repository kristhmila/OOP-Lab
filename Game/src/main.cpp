#include <string>
#include "Game.h"
#include "FixedLevels.h"
#include "RandomLevels.h"
#include "InfiniteLevels.h"
#include "FileSkin.h"
#include "StandardSkin.h"

template <class LevelStrategy>
void runGame(bool useFileSkin)
{
	if (useFileSkin){
		Game<LevelStrategy, FileSkin> game;
		game.start();
	}
	else{
		Game<LevelStrategy, StandardSkin> game;
		game.start();
	}
}

int main(int argc, char* argv[])
{
	std::string mode = "random";
	if (argc > 1){
		mode = argv[1];
	}

	bool useFileSkin = false;
	if (argc > 2 && std::string(argv[2]) == "file"){
		useFileSkin = true;
	}

	if (mode == "fixed"){
		runGame<FixedLevels>(useFileSkin);
	}
	else if (mode == "infinite"){
		runGame<InfiniteLevels>(useFileSkin);
	}
	else{
		runGame<RandomLevels<5> >(useFileSkin);
	}

	return 0;
}