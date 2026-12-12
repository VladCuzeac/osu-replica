#define MINIAUDIO_IMPLEMENTATION
#include "Map.h"

void Map::Setup(olc::PixelGameEngine *engine)
{
    Initial_Radius = int(std::min(engine->ScreenWidth(), engine->ScreenHeight()) * 0.070f);
    settings.one_percent_accuracy = 2.5 * Initial_Radius / 100.0;
    Trace_Size = std::min(engine->ScreenHeight(),engine->ScreenWidth()) * 0.08f;

    for (int i = 0; i < HIT_POOL_SIZE; i++)
    {
        ma_sound_init_from_file(&audio_engine, "sounds/hit.wav", MA_SOUND_FLAG_DECODE, NULL, NULL, &hit_sounds[i]);
    }
    
}

void Map::Play_Hitsound(float x, float screen_width)
{
    ma_sound &snd = hit_sounds[hit_index];
    hit_index = (hit_index + 1) % HIT_POOL_SIZE;

    ma_sound_set_volume(&snd, settings.Hitsound_Volume / 100.0f);

    // Bit of stereo
    float pan = ((x / screen_width) * 2.0f - 1.0f) * 0.5f;
    ma_sound_set_pan(&snd, std::clamp(pan, -0.6f, 0.6f));

    // 3. Variatie fina de pitch (0.98 - 1.02) pentru stream-uri naturale
    float pitch = 0.98f + (rand() % 5) * 0.01f;
    ma_sound_set_pitch(&snd, pitch);

    ma_sound_seek_to_pcm_frame(&snd, 0);
    ma_sound_start(&snd);
}

void Map::Read_Circle(std::ifstream &fin, int cnt, olc::PixelGameEngine *engine)
{
    float apparition_time;
    float start_x, start_y;
    int decreasing_speed;
    std::string number;

    fin >> apparition_time;
    fin >> start_x >> start_y;
    fin >> decreasing_speed;

    start_x *= engine->ScreenWidth();
    start_y *= engine->ScreenHeight();
    
    number = std::to_string(cnt);

    Object Circle;
    Circle.Type = Object_Type::Circle;
    Circle.apparition_time = apparition_time;
    Circle.start_x = start_x;
    Circle.start_y = start_y;
    Circle.curent_radius = Initial_Radius * 2.5;
    Circle.decreasing_speed = decreasing_speed;
    Circle.number = number;

    HitObject.push_back(Circle);
}

void Map::Read_Slider(std::ifstream &fin, int cnt, olc::PixelGameEngine *engine)
{
    float dist, travel_time;
    float apparition_time;
    float start_x, start_y, finish_x, finish_y;
    float decreasing_speed;
    float travel_speed;
    std::string number;

    fin >> apparition_time;
    fin >> start_x >> start_y >> finish_x >> finish_y;
    fin >> decreasing_speed;
    fin >> travel_speed;

    start_x *= engine->ScreenWidth();
    start_y *= engine->ScreenHeight();
    finish_x *= engine->ScreenWidth();
    finish_y *= engine->ScreenHeight();
    dist = std::hypot(start_x - finish_x, start_y - finish_y);
    travel_time = dist / (travel_speed * res_scale);
    number = std::to_string(cnt);

    Object Slider;
    Slider.Type = Object_Type::Slider;
    Slider.apparition_time = apparition_time;
    Slider.start_x = start_x;
    Slider.start_y = start_y;
    Slider.finish_x = finish_x;
    Slider.finish_y = finish_y;
    Slider.decreasing_speed = decreasing_speed;
    Slider.travel_speed = travel_speed;
    Slider.travel_time = travel_time;
    Slider.curent_radius = Initial_Radius * 2.5;
    Slider.number = number;

    HitObject.push_back(Slider);
}

void Map::Map_Reader(const std::string &FileName, olc::PixelGameEngine *engine)
{
    HitObject.clear();
    ObjectAward.clear();
    Trace.clear();
    Curent_Time = -2.0f;
    Score = 0;
    Combo = 1;
    int cnt = 1;
    
    std::ifstream fin(FileName);
    std::string Structure;
    if(!fin.is_open())
    {
        std::cerr << "Couldn't open map!\n";
        return;
    }

    while(fin >> Structure)
    {
        if(Structure == "Circle")
        {
            Read_Circle(fin, cnt, engine);
        }
        else if(Structure == "Slider")
        {
           Read_Slider(fin, cnt, engine);
        }

        if(Structure != "Spinner")
        {
            if(cnt + 1 <= 9) cnt++;
            else cnt = 1;
        }
    }

    fin.close();
}

void Map::DrawThickCircle(int x, int y, int Radius, olc::Pixel Color, olc::PixelGameEngine *engine)
{
    engine->DrawCircle(x, y, Radius, Color);
    engine->DrawCircle(x, y, Radius + 1, Color);
    engine->DrawCircle(x, y, Radius + 2, Color);
    engine->DrawCircle(x, y, Radius + 3, Color);
    engine->DrawCircle(x, y, Radius + 4, Color);
}

void Map::DrawNumber(int x, int y, int Scale, std::string number, olc::PixelGameEngine *engine)
{
    olc::vi2d glyph_size = (engine->GetTextSize(number) - olc::vi2d(1, 1)) * Scale;
    int text_x = x - glyph_size.x / 2;
    int text_y = y - glyph_size.y / 2;
    engine->DrawString(text_x, text_y, number, settings.Colors[settings.Curent_Circle_Color], Scale); 
}

void Map::Draw_Slider_Shape(std::list<Object>::iterator &s, olc::PixelGameEngine *engine)
{
    DrawThickCircle(s->start_x, s->start_y, Initial_Radius, settings.Colors[settings.Curent_Circle_Color], engine);
    DrawThickCircle(s->finish_x, s->finish_y, Initial_Radius, settings.Colors[settings.Curent_Circle_Color], engine);

    //Triangles to hide half of the final circle
    olc::vf2d vect = olc::vf2d(s->finish_x - s->start_x, s->finish_y - s->start_y).norm();
    int outer_radius = Initial_Radius + 4;
    int inner_radius = Initial_Radius - 1;
    olc::vi2d left_c1 = {int(s->start_x - vect.y * outer_radius), int(s->start_y + vect.x * outer_radius)};
    olc::vi2d right_c1 = {int(s->start_x + vect.y * outer_radius), int(s->start_y - vect.x * outer_radius)};
    olc::vi2d left_c2 = {int(s->finish_x - vect.y * outer_radius), int(s->finish_y + vect.x * outer_radius)};
    olc::vi2d right_c2 = {int(s->finish_x + vect.y * outer_radius), int(s->finish_y - vect.x * outer_radius)};

    engine->FillTriangle(left_c1, left_c2, right_c2, settings.Colors[settings.Curent_Circle_Color]);
    engine->FillTriangle(right_c1, right_c2, left_c1, settings.Colors[settings.Curent_Circle_Color]);

    left_c1 = {int(s->start_x - vect.y * inner_radius), int(s->start_y + vect.x * inner_radius)};
    right_c1 = {int(s->start_x + vect.y * inner_radius), int(s->start_y - vect.x * inner_radius)};
    left_c2 = {int(s->finish_x - vect.y * inner_radius), int(s->finish_y + vect.x * inner_radius)};
    right_c2 = {int(s->finish_x + vect.y * inner_radius), int(s->finish_y - vect.x * inner_radius)};

    engine->FillTriangle(left_c1, left_c2, right_c2, olc::BLACK);
    engine->FillTriangle(right_c1, right_c2, left_c1, olc::BLACK);
    engine->FillCircle(s->start_x, s->start_y, inner_radius, olc::BLACK);
    engine->FillCircle(s->finish_x, s->finish_y, inner_radius, olc::BLACK);
}

void Map::CreateTrace(std::list<Object>::iterator obj1, std::list<Object>::iterator obj2, olc::PixelGameEngine *engine)
{
    float center_dist = std::hypot(obj2->start_x - obj1->start_x, obj2->start_y - obj1->start_y);
    if(center_dist <= obj1->curent_radius + Initial_Radius) return;
    if(obj2->Type == Object_Type::Spinner) return;

    Trace_Object Curent;
    olc::vf2d vect = olc::vf2d(obj2->start_x - obj1->start_x, obj2->start_y - obj1->start_y).norm();
    Curent.finish_x = obj2->start_x - vect.x * Initial_Radius;
    Curent.finish_y = obj2->start_y - vect.y * Initial_Radius;
    Curent.start_x = obj1->start_x + vect.x * obj1->curent_radius;
    Curent.start_y = obj1->start_y + vect.y * obj1->curent_radius;
    Curent.vect = olc::vf2d(Curent.finish_x - Curent.start_x, Curent.finish_y - Curent.start_y).norm();

    float end_time = obj2->apparition_time + (1.5 * Initial_Radius / (obj2->decreasing_speed * res_scale));
    float need_time = (end_time - Curent_Time) * 0.5f;
    float dist = std::hypot(Curent.start_x - Curent.finish_x, Curent.start_y - Curent.finish_y);
    Curent.speed = (Trace_Size + dist) / need_time;
    Curent.total_dist = dist;
    Trace.push_back(Curent);
}

void Map::DrawTrace(std::list<Trace_Object>::iterator &obj, olc::PixelGameEngine *engine)
{
    float head_dist = std::min(obj->curent_dist, obj->total_dist);
    float tail_dist = std::max(0.0f, obj->curent_dist - Trace_Size);

    float head_x = obj->start_x + obj->vect.x * head_dist;
    float head_y = obj->start_y + obj->vect.y * head_dist;
    float tail_x = obj->start_x + obj->vect.x * tail_dist;
    float tail_y = obj->start_y + obj->vect.y * tail_dist;

    if(tail_dist >= obj->total_dist)
    {
        obj = Trace.erase(obj);
    }
    else
    {
        engine->DrawLine(tail_x, tail_y, head_x, head_y, settings.Colors[settings.Curent_Circle_Color]);
        obj++;
    }
}

void Map::Draw_Circle(std::list<Object>::iterator &obj, float fElapsedTime, int Scale, olc::vi2d &mouse, bool &hit, olc::PixelGameEngine *engine)
{   
    obj->curent_radius -= fElapsedTime * obj->decreasing_speed * res_scale;
    float dist = std::hypot(mouse.x - obj->start_x, mouse.y - obj->start_y);
    bool inside = (dist <= Initial_Radius);

    // Maximum accepted window for click
    float max_hit_window = settings.one_percent_accuracy * 23.0f;
    float min_radius = std::max(Initial_Radius * 0.45f, Initial_Radius - max_hit_window);

    if(inside && obj->curent_radius >= Initial_Radius) 
    {
        obj->last_seen = obj->curent_radius;
    }

    // Valid click just for 1 object per frame and in accepted click range
    if(hit && inside && obj->curent_radius <= Initial_Radius + max_hit_window)
    {
        hit = false; // Only 1 object is hit per frame
        Check_Click(obj->start_x, obj->start_y, obj->curent_radius, engine);
        if(std::next(obj) != HitObject.end())
        {
            CreateTrace(obj, std::next(obj), engine);
        }
        obj = HitObject.erase(obj);
        return;
    }

    // Relax Mode click when object disappear, with last seen position remembered at each frame
    if(settings.Relax_Mode && obj->curent_radius <= Initial_Radius)
    {
        Check_Click(obj->start_x, obj->start_y, obj->last_seen, engine);
        if(std::next(obj) != HitObject.end())
        {
            CreateTrace(obj, std::next(obj), engine);
        }
        obj = HitObject.erase(obj);
        return;
    }

    // Disappear by itself is noting above happened
    if(obj->curent_radius <= min_radius)
    {
        Miss_Click(obj->start_x, obj->start_y);
        if(std::next(obj) != HitObject.end())
        {
            CreateTrace(obj, std::next(obj), engine);
        }
        obj = HitObject.erase(obj);
        return;
    }

    DrawThickCircle(obj->start_x, obj->start_y, Initial_Radius, settings.Colors[settings.Curent_Circle_Color], engine);
    if(obj->curent_radius > Initial_Radius)
    {
        DrawThickCircle(obj->start_x, obj->start_y, obj->curent_radius, settings.Colors[settings.Curent_Circle_Color], engine);
    }
    DrawNumber(obj->start_x, obj->start_y, Scale, obj->number, engine);
    obj++;
}

void Map::Draw_Slider(std::list<Object>::iterator &obj, float fElapsedTime, int Scale, olc::vi2d &mouse, bool &hit, olc::PixelGameEngine *engine)
{
    if(obj->passed_time > obj->travel_time)
    {
        obj = HitObject.erase(obj);
        return;
    }

    obj->curent_radius -= fElapsedTime * obj->decreasing_speed * res_scale;
    bool hold = engine->GetMouse(0).bHeld || ((engine->GetKey(olc::Key::Z).bHeld || engine->GetKey(olc::Key::X).bHeld) && settings.Use_ZX);

    olc::vf2d vect = olc::vf2d(obj->finish_x - obj->start_x, obj->finish_y - obj->start_y).norm();
    float active_travel_time = std::max(0.0f, obj->passed_time);
    float travel_x = obj->start_x + vect.x * active_travel_time * (obj->travel_speed * res_scale);
    float travel_y = obj->start_y + vect.y * active_travel_time * (obj->travel_speed * res_scale);
    float dist = std::hypot(mouse.x - travel_x, mouse.y - travel_y);
    bool inside = (dist <= Initial_Radius);

    // Maximum accepted window for click
    float max_hit_window = settings.one_percent_accuracy * 23.0f;
    float min_radius = std::max(Initial_Radius * 0.45f, Initial_Radius - max_hit_window);

    if(inside && obj->curent_radius >= Initial_Radius)
    {
        obj->last_seen = obj->curent_radius;
    }

    // Valid click just for 1 object per frame and in accepted click range
    if(hit && inside && !obj->clicked && obj->curent_radius <= Initial_Radius + max_hit_window && obj->curent_radius >= min_radius)
    {
        hit = false; // Click consumed
        Check_Click(obj->start_x, obj->start_y, obj->curent_radius, engine);
        obj->clicked = 1;
    }

    Draw_Slider_Shape(obj, engine);
    if(obj->curent_radius > Initial_Radius)
    {
        DrawThickCircle(obj->start_x, obj->start_y, obj->curent_radius, settings.Colors[settings.Curent_Circle_Color], engine);
        DrawNumber(obj->start_x, obj->start_y, Scale, obj->number, engine);
    }
    else
    {
        obj->passed_time += fElapsedTime;

        DrawThickCircle(travel_x, travel_y, Initial_Radius, settings.Colors[settings.Curent_Circle_Color], engine);
        DrawNumber(travel_x, travel_y, Scale, obj->number, engine);

        if(!obj->clicked && settings.Relax_Mode)
        {
            Check_Click(obj->start_x, obj->start_y, obj->last_seen, engine);
            obj->clicked = 1;
        }
        else if(!obj->clicked && obj->curent_radius <= min_radius)
        {
            Miss_Click(obj->start_x, obj->start_y);
            obj->clicked = 1;
        }

        if(inside && (hold || settings.Relax_Mode))
        {
            Score += 100 * Combo;
        }
        else if(obj->clicked)
        {
            Combo = 1;
        }
    }
    obj++;
}

void Map::Draw_Game_Screen(olc::PixelGameEngine *engine, int Scale)
{
    std::string Curent_Score = "Score:" + std::to_string(Score);
    std::string Curent_Combo = "Combo:" + std::to_string(Combo);
    engine->DrawString(engine->ScreenWidth() * 0.05, engine->ScreenHeight() * 0.93, Curent_Score, olc::WHITE, Scale * 2);
    engine->DrawString(engine->ScreenWidth() * 0.75, engine->ScreenHeight() * 0.93, Curent_Combo, olc::WHITE, Scale * 2);
}

void Map::Miss_Click(int x, int y)
{
    ObjectAward.push_back({Award_Duration, x, y, "0", olc::RED});
    Combo = 1;
}

void Map::Check_Click(int x, int y, float radius, olc::PixelGameEngine *engine)
{
    float diff = std::abs(radius - Initial_Radius); // Accepted range for click

    if(diff <= settings.one_percent_accuracy * 7.0f)
    {
        Score += Combo * 300;
        Play_Hitsound(x, engine->ScreenWidth());
        ObjectAward.push_back({Award_Duration, x, y, "300", olc::GREEN});
    }
    else if(diff <= settings.one_percent_accuracy * 14.0f)
    {
        Score += Combo * 200;
        Play_Hitsound(x, engine->ScreenWidth());
        ObjectAward.push_back({Award_Duration, x, y, "200", olc::TANGERINE});
    }
    else if(diff <= settings.one_percent_accuracy * 23.0f)
    {
        Score += Combo * 100;
        Play_Hitsound(x, engine->ScreenWidth());
        ObjectAward.push_back({Award_Duration, x, y, "100", olc::YELLOW});
    }
    else
    {
        Combo = 0;
        ObjectAward.push_back({Award_Duration, x, y, "0", olc::RED});
    }
    Combo++;
}

bool Map::Map_Loader(float fElapsedTime, olc::PixelGameEngine *engine, int Scale)
{
    engine->Clear(olc::BLACK);
    Curent_Time += fElapsedTime;
    
    // For a short pause before starting map, so that player can prepare
    Draw_Game_Screen(engine, Scale);
    if(Curent_Time >= 0.0f)
    {
        olc::vi2d mouse = engine->GetMousePos();
        bool hit = engine->GetMouse(0).bPressed || ((engine->GetKey(olc::Key::Z).bPressed || engine->GetKey(olc::Key::X).bPressed) && settings.Use_ZX);
        

        auto it = HitObject.end();
        while (it != HitObject.begin())
        {
            --it;
            if (it->apparition_time > Curent_Time) continue;

            bool is_first = (it == HitObject.begin());
            auto prev_it = is_first ? HitObject.begin() : std::prev(it);

            if (it->Type == Object_Type::Circle)
            {
                Draw_Circle(it, fElapsedTime, Scale, mouse, hit, engine);
            }
            else if (it->Type == Object_Type::Slider)
            {
                Draw_Slider(it, fElapsedTime, Scale, mouse, hit, engine);
            }

            if (is_first) break;
            it = std::next(prev_it); // la următorul pas, --it îl va muta exact pe prev_it
        }

        for(auto it = Trace.begin(); it != Trace.end();)
        {
            it->curent_dist += fElapsedTime * it->speed;
            DrawTrace(it, engine);
        }

        for(auto it = ObjectAward.begin(); it != ObjectAward.end();)
        {
            it->duration -= fElapsedTime;
            if(it->duration > 0.0f)
            {
                engine->DrawString(it->x, it->y, it->quantity, it->color, Scale);
                it++;
            }
            else
            {
                it = ObjectAward.erase(it);
            }
        }
    }
     
    return HitObject.size() == 0 && ObjectAward.size() == 0 && (ma_sound_at_end(&curent_music) == MA_TRUE);
}