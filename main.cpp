#include "Game.h"

int main()
{
	Osu_Replica Run;
	if (Run.Construct(Game_Screen_Width, Game_Screen_Height, Pixel_Rate, Pixel_Rate, true, true))
		Run.Start();
	return 0;
}