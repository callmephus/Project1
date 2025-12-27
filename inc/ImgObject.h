#pragma once
#pragma once
#ifndef BASE_OBJECT_H
#define BASE_OBJECT_H

#include <SDL_image.h>
#include <SDL.h>
#include <string>


const int COLOR_KEY_RED = 167;
const int COLOR_KEY_GREEN = 175;
const int COLOR_KEY_BLUE = 180;
const int RENDERER_DRAW = 0xFF;

class ImgObject {
public:
	ImgObject();
	~ImgObject();

	void SetRect(const int& x, const int& y, const int& w, const int& h) { rect.x = x, rect.y = y, rect.w = w, rect.h = h; };
	SDL_Rect GetRect() const { return rect; }
	SDL_Texture* GetObject() const { return p_object; }

	bool LoadImg(std::string path, SDL_Renderer* screen);
	void Render(SDL_Renderer* des, const SDL_Rect* clip = NULL);
	void Free();
protected:
	SDL_Texture* p_object; // anh 
	SDL_Rect rect; // thong so 
};

#endif
