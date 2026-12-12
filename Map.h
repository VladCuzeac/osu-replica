#ifndef MAP_H
#define MAP_H

#include "olcPixelGameEngine.h"
#include "miniaudio.h"

#include <fstream>
#include <string>
#include <iostream>
#include <list>


class Osu_Replica;

struct Game_Setting{
        unsigned char Game_Volume = 100;
        unsigned char Hitsound_Volume = 100;
        bool pause = 0;
        bool music_on = 0;
        bool Relax_Mode = 0;
        bool Use_ZX = 0;
        int Curent_Difficulty = 0;
        int Curent_Circle_Color = 0;
        float one_percent_accuracy = 0;
        std::vector<std::string> Difficulties = {"Easy", "Medium", "Hard", "Extreme"};
        std::vector<olc::Pixel> Colors = {olc::WHITE, olc::CYAN, olc::DARK_GREEN, olc::DARK_RED, olc::DARK_YELLOW, olc::MAGENTA, olc::TANGERINE};
};

enum Object_Type { Circle, Slider, Spinner};

struct Object
{
    Object_Type Type;
    float apparition_time;
    float start_x, start_y;
    float finish_x, finish_y;
    float decreasing_speed;
    int travel_speed;
    int curent_radius;
    float travel_time;
    float passed_time = 0.0f;
    std::string number;
    bool auto_hit = 0;
    bool clicked = 0;
    int last_seen = 99999;
};

struct Award
{
    float duration;
    int x, y;
    std::string quantity;
    olc::Pixel color;
};

struct Trace_Object
{
    float start_x, start_y;
    float finish_x, finish_y;
    float speed;
    float total_dist;
    float curent_dist = 0.0f;
    olc::vf2d vect;
};

class Map
{
    friend class Osu_Replica;
    private:
        static const int HIT_POOL_SIZE = 10;
        ma_sound hit_sounds[HIT_POOL_SIZE];
        int hit_index = 0;
        ma_engine audio_engine;
        ma_sound curent_music;

        std::list<Object> HitObject;
        std::list<Award> ObjectAward;
        std::list<Trace_Object> Trace;
        Game_Setting settings;
        float Curent_Time = 0.0f;
        float res_scale;
        int Initial_Radius = 30;
        float Trace_Size;
        float Award_Duration = 0.5f;
        long Score = 0;
        int Combo = 1;
    public:
        void Setup(olc::PixelGameEngine *engine);
        
        void Map_Reader(const std::string &FileName, olc::PixelGameEngine *engine);
        void Read_Circle(std::ifstream &fin, int cnt, olc::PixelGameEngine *engine);
        void Read_Slider(std::ifstream &fin, int cnt, olc::PixelGameEngine *engine);
        
        void Play_Hitsound(float x, float screen_width);
        bool Map_Loader(float fElapsedTime, olc::PixelGameEngine *engine, int Scale);
        void Draw_Slider_Shape(std::list<Object>::iterator &s, olc::PixelGameEngine *engine);
        void DrawThickCircle(int x, int y, int Radius, olc::Pixel Color, olc::PixelGameEngine *engine);
        void DrawNumber(int x, int y, int Scale, std::string number, olc::PixelGameEngine *engine);
        void CreateTrace(std::list<Object>::iterator obj1, std::list<Object>::iterator obj2, olc::PixelGameEngine *engine);
        void DrawTrace(std::list<Trace_Object>::iterator &obj, olc::PixelGameEngine *engine);
        void Draw_Game_Screen(olc::PixelGameEngine *engine, int Scale);
        void Draw_Circle(std::list<Object>::iterator &obj, float fElapsedTime, int Scale, olc::vi2d &mouse, bool &hit, olc::PixelGameEngine *engine);
        void Draw_Slider(std::list<Object>::iterator &obj, float fElapsedTime, int Scale, olc::vi2d &mouse, bool &hit, olc::PixelGameEngine *engine);
        void Draw_Slider(std::list<Object>::iterator &obj, float fElapsedTime, int Scale, olc::vi2d &mouse, olc::PixelGameEngine *engine);
        void Check_Click(int x, int y, float radius, olc::PixelGameEngine *engine);
        void Miss_Click(int x, int y);
};


#endif