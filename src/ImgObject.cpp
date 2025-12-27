#include "ImgObject.h"


ImgObject::ImgObject() {
	p_object = NULL;
	rect.x = 0;
	rect.y = 0;
	rect.w = 0;
	rect.h = 0;
}

ImgObject :: ~ImgObject() {
	Free();
}

bool ImgObject::LoadImg(std::string path, SDL_Renderer* screen) {
	SDL_Texture* new_Texture = NULL;

	SDL_Surface* load_surface = IMG_Load(path.c_str());
	if (load_surface != NULL) {
		SDL_SetColorKey(load_surface, SDL_TRUE, SDL_MapRGB(load_surface-> format, COLOR_KEY_RED, COLOR_KEY_GREEN, COLOR_KEY_BLUE)); // Xoa background
		new_Texture = SDL_CreateTextureFromSurface(screen, load_surface); // xoa nen 
		if (new_Texture != NULL) {
			rect.w = load_surface->w; 
			rect.h = load_surface->h;
		}
		SDL_FreeSurface(load_surface);
		p_object = new_Texture; 
	}
	return p_object != NULL;
}

void ImgObject::Render(SDL_Renderer* des, const SDL_Rect* clip /* = NULL*/) {
	SDL_Rect renderquad = { rect.x, rect.y, rect.w, rect.h };
	SDL_RenderCopy(des, p_object, clip, &renderquad);

}

void ImgObject::Free() {
	if (p_object != NULL) {
		SDL_DestroyTexture(p_object);
		p_object = NULL;
	}
	rect.x = 0;
	rect.y = 0;
	rect.w = 0;
	rect.h = 0;
}

