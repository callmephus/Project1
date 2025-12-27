#ifndef TEXT_OBJECT_H
#define TEXT_OBJECT_H

#include <string>
#include <SDL.h>
#include <SDL_ttf.h>

void renderTexture(SDL_Renderer* renderer, SDL_Texture* texture, int x, int y, int w, int h);

struct Text {
    std::string text_val;
    SDL_Color text_color;
    int x, y, w, h;
    void set_Text(std::string _text_val, SDL_Color _text_color, int _x, int _y, int _w, int _h);
    void create_Text_texture(TTF_Font* font, SDL_Renderer* renderer);
};

#endif // TEXT_OBJ_H