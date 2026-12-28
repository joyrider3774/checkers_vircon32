#ifndef GFX_H
#define GFX_H

#include "video.h"
#include "string.h"
#include "commonvars.h"
#include "images.h"
#include "libs/DrawPrimitives/draw_primitives.h"

// ===========================================================================
// The pictures: every one is a region of one of the textures tools/make_assets.py made, with the same
// number as its IMG_ name. They are drawn at the Playdate version's coordinates, turned into the
// Vircon32 screen's
// ===========================================================================

void SetupImages()
{
	for (int i = 0; i < IMAGE_COUNT; i++)
	{
		int x = imageRects[i][1];
		int y = imageRects[i][2];
		select_texture(imageRects[i][0]);
		select_region(i);
		define_region(x, y, x + imageRects[i][3] - 1, y + imageRects[i][4] - 1, x, y);
	}
}

int ImageWidth(int img)
{
	return imageRects[img][3];
}

int ImageHeight(int img)
{
	return imageRects[img][4];
}

//at a point of the Vircon32 screen
void DrawImageScreen(int img, int x, int y)
{
	select_texture(imageRects[img][0]);
	select_region(img);
	draw_region_at(x, y);
}

//at a point of the Playdate version's screen
void DrawImage(int img, int x, int y)
{
	DrawImageScreen(img, SX(x), SY(y));
}

//the wooden bars on either side of the screen
void DrawSideBars()
{
	DrawImageScreen(IMG_SIDEBARLEFT, 0, 0);
	DrawImageScreen(IMG_SIDEBARRIGHT, screen_width - SCREEN_X, 0);
}

//A rectangle filled with a colour, in the Playdate version's coordinates
void FillRect(int x, int y, int w, int h, int color)
{
	set_multiply_color(color);
	draw_filled_rectangle(SX(x), SY(y), SX(x + w) - 1, SY(y + h) - 1);
	set_drawing_scale(1.0, 1.0);
	set_multiply_color(color_white);
}

//text in the BIOS font (10x20) at a point of the Vircon32 screen
void PrintScreen(int x, int y, int* text, int color)
{
	set_multiply_color(color);
	print_at(x, y, text);
	set_multiply_color(color_white);
}

#endif
