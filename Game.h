#ifndef GAME_H
#define GAME_H

#include "olcPixelGameEngine.h"


#include <windows.h>
#include <filesystem>
#include "Map.h"


#define Game_Screen_Width 1920
#define Game_Screen_Height 1080 
#define Pixel_Rate 1


struct Map_Setting
{
    std::string name;
    std::string name_path;
    std::string image_path;
    std::string sound_path;
    olc::Sprite* sprite = nullptr;
    olc::Decal* decal = nullptr;
};

class Osu_Replica : public olc::PixelGameEngine
{
private:
    Map Curent_Map;
    std::vector<Map_Setting> Map_Folder;
    std::string base_path = "maps/" + Curent_Map.settings.Difficulties[Curent_Map.settings.Curent_Difficulty];
    int Map_index = 0;

    enum Screen_State {Main_Menu, Select_Map, Play, Pause, Settings, Quit_Game};
    Screen_State Screen = Main_Menu;
    bool Update_Screen(float fElapsedTime);
    void Update_Screen_Main_Menu();
    void Update_Screen_Select_Map(float fElapsedTime);
    void Update_Screen_Pause();
    void Update_Screen_Settings();
    bool Button(int x, int y, const std::string &s);
    void CheckBox(int x, int y, int width, int height, bool &Setting);
    void Slider(int x, int y, int len, unsigned char &state);
    void Stepper(int x, int y, int width, int height, int &Curent_state, const std::vector<std::string> &States);
    void Color_Stepper(int x, int y, int width, int height, int &Curent_state, const std::vector<olc::Pixel> &States);
    bool Image_Box(int x, int y, int width, int height, Map_Setting &map);
    void Load_Map(std::string &path);
    void Control_Music();
    void Clean();
    olc::vi2d Center_String(int center_x, int center_y, const std::string &s, int scale);
    
public:
	Osu_Replica();
	bool OnUserCreate() override;
	bool OnUserUpdate(float fElapsedTime) override;
};



#endif