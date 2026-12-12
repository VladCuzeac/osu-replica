#define OLC_PGE_APPLICATION
#include "Game.h"

bool Close_Game = 0;
int Scale = 0;

Osu_Replica::Osu_Replica()
{
	sAppName = "Osu_Replica";
}

bool Osu_Replica::OnUserCreate()
{
    Scale = std::max(1, std::min(ScreenWidth() / 270, ScreenHeight() / 160));
    Curent_Map.res_scale = ScreenHeight() / 1080.0f;
    ma_engine_init(NULL, &Curent_Map.audio_engine);
    Curent_Map.Setup(this);
    Load_Map(base_path);
	return true;
}

bool Osu_Replica::OnUserUpdate(float fElapsedTime)
{
    return Update_Screen(fElapsedTime);
}

olc::vi2d Osu_Replica::Center_String(int center_x, int center_y, const std::string &s, int scale)
{
    olc::vi2d String_Size = GetTextSize(s) * scale;
    olc::vi2d Centred_Position = {center_x - (String_Size.x / 2), center_y - (String_Size.y /2)};
    return Centred_Position;
}

bool Osu_Replica::Button(int x, int y, const std::string &s){
    olc::vi2d Size = GetTextSize(s) * Scale; //Gets the string size
    olc::vi2d Position = {x - (Size.x / 2), y - (Size.y / 2)}; //Centers the string text 

    olc::vi2d Mouse = GetMousePos();
    //Check if inside the rectangle of text box
    bool check = (Mouse.x >= Position.x && Mouse.x < Position.x + Size.x && Mouse.y >= Position.y && Mouse.y <= Position.y + Size.y);

    DrawString(Position, s, check ? olc::MAGENTA : olc::WHITE, Scale);
    return check && GetMouse(0).bPressed;
}

void Osu_Replica::CheckBox(int x, int y, int width, int height, bool &Setting)
{
    int corner_x = x - width / 2;
    int corner_y = y - height / 2;
    int border = std::max(2.0, Scale * 0.5);
    olc::vi2d mouse = GetMousePos();
    bool inside = (mouse.x >= corner_x && mouse.x <= corner_x + width && mouse.y >= corner_y && mouse.y <= corner_y + height);

    FillRect(corner_x, corner_y, width, height, olc::WHITE);
    FillRect(corner_x + border, corner_y + border, width - 2 * border, height - 2 * border, olc::BLACK); //Just for high resolution, cuz 1px is sometimes invsible
    
    if(inside && GetMouse(0).bPressed) Setting = !Setting; 
    if(Setting) FillRect(corner_x + border, corner_y + border, width - 2 * border, height - 2 * border, olc::DARK_GREEN);
    
}

void Osu_Replica::Slider(int x, int y, int len, unsigned char &state)
{
    olc::vi2d mouse = GetMousePos();
    bool active = (mouse.x >= x - len * 0.5 && mouse.x <= x + len * 0.5 && abs(mouse.y - y) <= Scale * 5);
    if(active && GetMouse(0).bHeld)
    {
        state = ((mouse.x - (x - len * 0.5)) * 100.0) / len;
    }

    std::string curent_volume = std::to_string(state);
    int line_h = std::max(1.0, Scale * 0.5);
    FillRect(x - len / 2, y - line_h / 2, len, line_h, olc::WHITE);
    //DrawLine(x - len * 0.5, y, x + len * 0.5, y, olc::WHITE);
    DrawString(x + len * 0.5 + (5 * Scale), y - (GetTextSize(curent_volume) * Scale).y * 0.5, curent_volume, olc::WHITE, Scale);
    FillCircle(x - len * 0.5 + ((state / 100.0) * len), y, Scale * 5, olc::WHITE);
    
}

void Osu_Replica::Stepper(int x, int y, int width, int height, int &Curent_state, const std::vector<std::string> &States)
{
    olc::vi2d mouse = GetMousePos();
    std::string Text = States[Curent_state];
    
    int center_x = x - (GetTextSize(Text) * Scale).x * 0.5;
    int left_x = x - (GetTextSize("Space") * Scale).x;
    int right_x = x + (GetTextSize("Space") * Scale).x;

    bool left_check = (mouse.x >= (left_x - 4 * Scale) && mouse.x <= (left_x) && mouse.y >= (y - height * 0.5) && mouse.y <= (y + height * 0.5));
    bool right_check = (mouse.x >= (right_x) && mouse.x <= (right_x + 4 * Scale) && mouse.y >= (y - height * 0.5) && mouse.y <= (y + height * 0.5));

    if(right_check && GetMouse(0).bPressed) Curent_state = std::min(Curent_state + 1, int(States.size()) - 1);
    if(left_check && GetMouse(0).bPressed) Curent_state = std::max(0, Curent_state - 1);

    DrawString(center_x, y - height * 0.5, Text , olc::WHITE, Scale);
    FillTriangle(left_x - Scale * 4, y, left_x, y - height * 0.5, left_x, y + height * 0.5, left_check ? olc::MAGENTA : olc::WHITE);
    FillTriangle(right_x + 4 * Scale, y, right_x , y - height * 0.5, right_x, y + height * 0.5, right_check ? olc::MAGENTA : olc::WHITE);
}

void Osu_Replica::Color_Stepper(int x, int y, int width, int height, int &Curent_state, const std::vector<olc::Pixel> &States)
{
    olc::vi2d mouse = GetMousePos();
    
    bool left_check = (mouse.x >= (x - 5 * Scale) && mouse.x <= (x - 2 * Scale) && mouse.y >= (y - height * 0.5) && mouse.y <= (y + height * 0.5));
    bool right_check = (mouse.x >= (x + width + 2 * Scale) && mouse.x <= (x + width + 5 * Scale) && mouse.y >= (y - height * 0.5) && mouse.y <= (y + height * 0.5));

    if(left_check && GetMouse(0).bPressed) Curent_state = std::max(0, Curent_state - 1);
    if(right_check && GetMouse(0).bPressed) Curent_state = std::min(int(States.size()) - 1, Curent_state + 1);

    olc::Pixel Color = States[Curent_state];

    FillRect(x, y - height * 0.5, width, height, Color);
    FillTriangle(x - 5 * Scale, y , x - 2 * Scale, y - height * 0.5, x - 2 * Scale, y + height * 0.5, left_check ? olc::MAGENTA : olc::WHITE);
    FillTriangle(x + width + 5 * Scale, y, x + width + 2 * Scale, y - height * 0.5, x + width + 2 * Scale, y + height * 0.5, right_check ? olc::MAGENTA : olc::WHITE);
}

bool Osu_Replica::Image_Box(int x, int y, int width, int height, Map_Setting &map)
{
    int center_x = x - width * 0.5;
    int center_y = y - height * 0.5;
    olc::vi2d mouse = GetMousePos();

    olc::vi2d left1 = {int(x - width * 0.6), y}, left2 = {int(x - width * 0.55), int(y - height * 0.05)} , left3 = {int(x - width * 0.55), int(y + height * 0.05)};
    olc::vi2d right1 = {int(x + width * 0.60), y}, right2 = {int(x + width * 0.55), int(y - height * 0.05)}, right3 = {int(x + width * 0.55), int(y + height * 0.05)};

    bool left_check = (mouse.x >= left1.x && mouse.x <= left2.x && mouse.y >= left2.y && mouse.y <= left3.y);
    bool right_check = (mouse.x >= right2.x && mouse.x <= right1.x && mouse.y >= right2.y && mouse.y <= right3.y);
    bool inside_check = (mouse.x >= center_x && mouse.x <= center_x + width && mouse.y >= center_y && mouse.y <= center_y + height);

    if(inside_check && GetMouse(0).bPressed)
    {
        Curent_Map.Map_Reader(Map_Folder[Map_index].name_path, this);
        ma_sound_init_from_file(&Curent_Map.audio_engine, Map_Folder[Map_index].sound_path.c_str(), MA_SOUND_FLAG_STREAM, NULL, NULL, &Curent_Map.curent_music);
        ma_sound_set_volume(&Curent_Map.curent_music, float(Curent_Map.settings.Game_Volume / 100.0f));
        return true;
    }
    if(left_check && GetMouse(0).bPressed)
    {
        Map_index = std::max(0, Map_index - 1);
    }
    if(right_check && GetMouse(0).bPressed)
    {
        Map_index = std::min(int(Map_Folder.size()) - 1, Map_index + 1);
    }

    FillRect(center_x, center_y, width, height, inside_check ? olc::MAGENTA : olc::WHITE);
    FillRect(center_x + 5, center_y + 5 , width - 10, height - 10, olc::BLACK);
    DrawString(Center_String(ScreenWidth() * 0.5, y + height * 0.6, Map_Folder[Map_index].name, Scale), Map_Folder[Map_index].name, olc::WHITE, Scale);

    if (map.decal != nullptr && map.sprite != nullptr && map.sprite->width > 0 && map.sprite->height > 0)
    {
        olc::vf2d img_pos = { float(center_x + 5), float(center_y + 5) };
        olc::vf2d img_scale = {
            float(width - 10) / float(map.sprite->width),
            float(height - 10) / float(map.sprite->height)
        };
        DrawDecal(img_pos, map.decal, img_scale);
    }

    FillTriangle(left1, left2, left3, left_check ? olc::MAGENTA: olc::WHITE);
    FillTriangle(right1, right2, right3, right_check ? olc::MAGENTA : olc::WHITE);

    return false;
}

void Osu_Replica::Load_Map(std::string &path)
{
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) return;

    for (auto &m : Map_Folder)
    {
        delete m.decal;
        delete m.sprite;
    }
    Map_Folder.clear();

    for(auto &it : std::filesystem::directory_iterator(path))
    {   
        if(it.is_directory())
        {
            Map_Setting To_Add;
            bool found = false;
            for(auto &file : std::filesystem::directory_iterator(it))
            {
                std::filesystem::path ext = file.path().extension();
                if(ext == ".txt")
                {
                    To_Add.name = file.path().stem().string();
                    To_Add.name_path = file.path().string();
                    found = true;
                }
                else if(ext == ".png" || ext == ".jpg" || ext == ".jpeg")
                {
                    To_Add.image_path = file.path().string();
                }
                else if(ext == ".wav" || ext == ".mp3" || ext == ".ogg")
                {
                    To_Add.sound_path = file.path().string();
                }
            }

            if(found)
            {
                if (!To_Add.image_path.empty())
                {
                    To_Add.sprite = new olc::Sprite(To_Add.image_path);
                    To_Add.decal  = new olc::Decal(To_Add.sprite);
                }
                Map_Folder.push_back(To_Add);
            }
        }
    }
}

void Osu_Replica::Control_Music()
{
    if(!Curent_Map.settings.music_on && !Curent_Map.settings.pause)
    {
        Curent_Map.settings.music_on = 1;
        ma_sound_start(&Curent_Map.curent_music);
    }
    if(Curent_Map.settings.pause)
    {
        Curent_Map.settings.music_on = 0;
        ma_sound_stop(&Curent_Map.curent_music);
    }
}

void Osu_Replica::Clean()
{
    for(auto &it : Map_Folder)
    {
        delete it.decal;
        delete it.sprite;
    }
}

bool Osu_Replica::Update_Screen(float fElapsedTime){
    switch (Screen)
    {
        case Screen_State::Main_Menu: 
        {
            Clear(olc::BLACK);
            Update_Screen_Main_Menu();
            break;
        }
        case Screen_State::Select_Map:
        {    
            Clear(olc::BLACK);
            Update_Screen_Select_Map(fElapsedTime);
            break;
        }
        case Screen_State::Play:
        {       
            if (GetKey(olc::Key::ESCAPE).bPressed)
            {
                Curent_Map.settings.pause = true;
                Control_Music();
                Screen = Screen_State::Pause;
                break;
            }

            if (Curent_Map.Curent_Time >= 0.0f)
            {
                Control_Music();
            }
            
            if(Curent_Map.Map_Loader(fElapsedTime, this, Scale * 0.5))
            {
                Screen = Screen_State::Select_Map;
                Curent_Map.settings.music_on = 0;
                ma_sound_uninit(&Curent_Map.curent_music);
            }
            break;
        }
        case Screen_State::Pause:
        {
            Update_Screen_Pause();
            break;
        }
        case Screen_State::Settings:
        {    
            Clear(olc::BLACK);
            Update_Screen_Settings();
            break;
        }
        case Screen_State::Quit_Game: 
            Clear(olc::BLACK);
            Clean();
            ma_engine_uninit(&Curent_Map.audio_engine);
            return false;
    }
    return true;
}

void Osu_Replica::Update_Screen_Pause()
{
    std::string Pause = "Pause";
    std::string Continue = "Continue";
    std::string Back = "Back to menu";
    int width = ScreenWidth() * 0.4;
    int height = ScreenHeight() * 0.3;

    
    DrawString(Center_String(ScreenWidth() * 0.5, ScreenHeight() * 0.1, Pause, Scale), Pause, olc::WHITE, Scale);
    
    if(GetKey(olc::Key::ESCAPE).bPressed)
    {
        Curent_Map.settings.pause = 0;
        Screen = Screen_State::Play;
    }

    if(Button(ScreenWidth() * 0.5, ScreenHeight() * 0.85, Back))
    {
        Curent_Map.settings.pause = false;
        Curent_Map.settings.music_on = false;
        ma_sound_stop(&Curent_Map.curent_music);
        ma_sound_uninit(&Curent_Map.curent_music);
        Curent_Map.HitObject.clear();
        Curent_Map.ObjectAward.clear();
        Curent_Map.Trace.clear();
        Screen = Screen_State::Select_Map;
    }

}

void Osu_Replica::Update_Screen_Main_Menu()
{
    const std::string Game_Name = "Osu_Replica!";
    const std::string Select_Map = "Select Map";
    const std::string Settings = "Settings";
    const std::string Quit = "Quit(";

    //Click on Select Map
    if(Button(ScreenWidth() / 2, ScreenHeight() / 1.95, Select_Map))
    {
        Screen = Screen_State::Select_Map;
    }
    //Click on Settings
    if(Button(ScreenWidth() / 2, ScreenHeight() / 1.6, Settings))
    {
        Screen = Screen_State::Settings;
    }
    //Click on Quit
    if(Button(ScreenWidth() / 2, ScreenHeight() / 1.35, Quit))
    {
        Screen = Screen_State::Quit_Game;
    }
    //Draw Game Name
    DrawString(Center_String(ScreenWidth() / 2, ScreenHeight() / 3, Game_Name, Scale * 2), Game_Name, olc::WHITE, Scale * 2);
}

void Osu_Replica::Update_Screen_Settings()
{   
    const std::string Settings_Text = "Settings";
    const std::string Back_Text = "Back";
    const std::string Music_Text = "Music Vol:";
    const std::string Hitsound_Text = "Hitsound Vol:";
    const std::string Difficulty_Text = "Difficulty:";
    const std::string Circle_Text = "Circle Color:";
    const std::string Keyboard_Text = "Use Z/X keys:";
    const std::string Relax_Mode = "Relax Mode:";

    const int Rect_x = ScreenWidth() * 0.15, Rect_y = ScreenHeight() * 0.22;
    const int Rect_w = ScreenWidth() * 0.70, Rect_h = ScreenHeight() * 0.56;
    const int text_x = Rect_x + Rect_w * 0.08;
    const int checkbox_size = Scale * 6;
    const int row[6] = {
        int(Rect_y + Rect_h * 0.13f),
        int(Rect_y + Rect_h * 0.275f),
        int(Rect_y + Rect_h * 0.42f),
        int(Rect_y + Rect_h * 0.565f),
        int(Rect_y + Rect_h * 0.71f),
        int(Rect_y + Rect_h * 0.855f)
    };

    DrawString(Center_String(ScreenWidth() * 0.5, ScreenHeight() * 0.17, Settings_Text, Scale), Settings_Text, olc::WHITE, Scale);
    DrawRect(Rect_x, Rect_y, Rect_w, Rect_h, olc::WHITE);
    DrawRect(Rect_x + 1, Rect_y + 1, Rect_w - 2, Rect_h - 2, olc::WHITE);

    DrawString(text_x, row[0] - (GetTextSize(Music_Text) * Scale).y * 0.5, Music_Text, olc::WHITE, Scale);
    DrawString(text_x, row[1] - (GetTextSize(Hitsound_Text) * Scale).y * 0.5, Hitsound_Text, olc::WHITE, Scale);
    DrawString(text_x, row[2] - (GetTextSize(Difficulty_Text) * Scale).y * 0.5, Difficulty_Text, olc::WHITE, Scale);
    DrawString(text_x, row[3] - (GetTextSize(Circle_Text) * Scale).y * 0.5, Circle_Text, olc::WHITE, Scale);
    DrawString(text_x, row[4] - (GetTextSize(Keyboard_Text) * Scale).y * 0.5, Keyboard_Text, olc::WHITE, Scale);
    DrawString(text_x, row[5] - (GetTextSize(Relax_Mode) * Scale).y * 0.5, Relax_Mode, olc::WHITE, Scale);
    
    Slider(text_x + (GetTextSize(Music_Text) * Scale).x + (Rect_w * 0.18), row[0], Rect_w * 0.26, Curent_Map.settings.Game_Volume);
    Slider(text_x + (GetTextSize(Hitsound_Text) * Scale).x + (Rect_w * 0.18), row[1], Rect_w * 0.26, Curent_Map.settings.Hitsound_Volume);
    Stepper(text_x + (GetTextSize(Difficulty_Text) * Scale).x + (Rect_w * 0.25), row[2], Rect_w * 0.2, checkbox_size, Curent_Map.settings.Curent_Difficulty, Curent_Map.settings.Difficulties);
    Color_Stepper(text_x + (GetTextSize(Circle_Text) * Scale).x + (Rect_w * 0.10), row[3], checkbox_size, checkbox_size, Curent_Map.settings.Curent_Circle_Color, Curent_Map.settings.Colors);
    CheckBox(text_x + (GetTextSize(Keyboard_Text) * Scale).x + (Rect_w * 0.05), row[4], checkbox_size, checkbox_size, Curent_Map.settings.Use_ZX);
    CheckBox(text_x + (GetTextSize(Relax_Mode) * Scale).x + (Rect_w * 0.05), row[5], checkbox_size, checkbox_size, Curent_Map.settings.Relax_Mode);

    if(Button(ScreenWidth() * 0.5, ScreenHeight() * 0.9, Back_Text))
    {
        base_path = "maps/" + Curent_Map.settings.Difficulties[Curent_Map.settings.Curent_Difficulty];
        Load_Map(base_path);
        Map_index = 0;
        Screen = Screen_State::Main_Menu;       
    }
}

void Osu_Replica::Update_Screen_Select_Map(float fElapsedTime)
{
    std::string Text = "Back";
    std::string difficulty = Curent_Map.settings.Difficulties[Curent_Map.settings.Curent_Difficulty];

    DrawString(Center_String(ScreenWidth() * 0.5, ScreenHeight() * 0.1, difficulty, Scale), difficulty, olc::WHITE, Scale);
    if(Button(ScreenWidth() * 0.5, ScreenHeight() * 0.95, Text))
    {
        Screen = Screen_State::Main_Menu;
    }
    if(Image_Box(ScreenWidth() * 0.5, ScreenHeight() * 0.5, ScreenWidth() * 0.6, ScreenHeight() * 0.6, Map_Folder[Map_index]))
    {
        Screen = Screen_State::Play;
    }
    
    
}