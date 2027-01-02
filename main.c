#include <stdint.h>
#include "engine/engine.h"

#ifndef BUILD_PC
	extern uint32_t __bss_start, __bss_end;
#endif

static const api_t *api;
static uint32_t frame;

static void press_up() { api->set_rect_color(90, 47, 160, 117, api->rgb_to_display_color(255, 255, 255)); }
static void hold_up() { api->set_rect_color(120, 77, 130, 87, api->rgb_to_display_color(0, 0, 0)); }
static void release_up() { api->set_rect_color(92, 49, 158, 115, api->rgb_to_display_color(0, 0, 0)); }

static void press_down() { api->set_rect_color(90, 203, 160, 273, api->rgb_to_display_color(255, 255, 255)); }
static void hold_down() { api->set_rect_color(120, 233, 130, 243, api->rgb_to_display_color(0, 0, 0)); }
static void release_down() { api->set_rect_color(92, 205, 158, 271, api->rgb_to_display_color(0, 0, 0)); }

static void press_left() { api->set_rect_color(10, 125, 80, 195, api->rgb_to_display_color(255, 255, 255)); }
static void hold_left() { api->set_rect_color(40, 155, 50, 165, api->rgb_to_display_color(0, 0, 0)); }
static void release_left() { api->set_rect_color(12, 127, 78, 193, api->rgb_to_display_color(0, 0, 0)); }

static void press_right() { api->set_rect_color(170, 125, 240, 195, api->rgb_to_display_color(255, 255, 255)); }
static void hold_right() { api->set_rect_color(200, 155, 210, 165, api->rgb_to_display_color(0, 0, 0)); }
static void release_right() { api->set_rect_color(172, 127, 238, 193, api->rgb_to_display_color(0, 0, 0)); }

static void press_a() { api->set_rect_color(325, 203, 395, 273, api->rgb_to_display_color(0, 255, 0)); }
static void hold_a() { api->set_rect_color(355, 233, 365, 243, api->rgb_to_display_color(0, 0, 0)); }
static void release_a() { api->set_rect_color(327, 205, 393, 271, api->rgb_to_display_color(0, 0, 0)); }

static void press_b() { api->set_rect_color(405, 125, 475, 195, api->rgb_to_display_color(255, 0, 0)); }
static void hold_b() { api->set_rect_color(435, 155, 445, 165, api->rgb_to_display_color(0, 0, 0)); }
static void release_b() { api->set_rect_color(407, 127, 473, 193, api->rgb_to_display_color(0, 0, 0)); }

static void press_x() { api->set_rect_color(245, 125, 315, 195, api->rgb_to_display_color(0, 0, 255)); }
static void hold_x() { api->set_rect_color(275, 155, 285, 165, api->rgb_to_display_color(0, 0, 0)); }
static void release_x() { api->set_rect_color(247, 127, 313, 193, api->rgb_to_display_color(0, 0, 0)); }

static void press_y() { api->set_rect_color(325, 47, 395, 117, api->rgb_to_display_color(255, 255, 0)); }
static void hold_y() { api->set_rect_color(355, 77, 365, 87, api->rgb_to_display_color(0, 0, 0)); }
static void release_y() { api->set_rect_color(327, 49, 393, 115, api->rgb_to_display_color(0, 0, 0)); }

static void game_init(const api_t *a)
{
	// OS does this already
	#ifndef BUILD_PC
		// keep this, it clears RAM so variables init as 0.
		for (uint32_t *p = &__bss_start; p < &__bss_end; p++) *p = 0;
	#endif

	api = a;
	api->engine_log("hi from the game\n");

	api->set_screen_color(api->rgb_to_display_color(0, 0, 0));

	// Square: 70×70 px
	// Spacing: 8 px
	// Left/right border: 10 px
	// Top/bottom border: 47 px

	press_up();
	release_up();
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_UP, press_up);
	api->register_joystick_callback(JOYSTICK_HELD, JOYSTICK_UP, hold_up);
	api->register_joystick_callback(JOYSTICK_RELEASED, JOYSTICK_UP, release_up);

	press_down();
	release_down();
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_DOWN, press_down);
	api->register_joystick_callback(JOYSTICK_HELD, JOYSTICK_DOWN, hold_down);
	api->register_joystick_callback(JOYSTICK_RELEASED, JOYSTICK_DOWN, release_down);

	press_left();
	release_left();
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_LEFT, press_left);
	api->register_joystick_callback(JOYSTICK_HELD, JOYSTICK_LEFT, hold_left);
	api->register_joystick_callback(JOYSTICK_RELEASED, JOYSTICK_LEFT, release_left);

	press_right();
	release_right();
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_RIGHT, press_right);
	api->register_joystick_callback(JOYSTICK_HELD, JOYSTICK_RIGHT, hold_right);
	api->register_joystick_callback(JOYSTICK_RELEASED, JOYSTICK_RIGHT, release_right);

	press_a();
	release_a();
	api->register_button_callback(BUTTON_PRESSED, BUTTON_A, press_a);
	api->register_button_callback(BUTTON_HELD, BUTTON_A, hold_a);
	api->register_button_callback(BUTTON_RELEASED, BUTTON_A, release_a);

	press_b();
	release_b();
	api->register_button_callback(BUTTON_PRESSED, BUTTON_B, press_b);
	api->register_button_callback(BUTTON_HELD, BUTTON_B, hold_b);
	api->register_button_callback(BUTTON_RELEASED, BUTTON_B, release_b);

	press_x();
	release_x();
	api->register_button_callback(BUTTON_PRESSED, BUTTON_X, press_x);
	api->register_button_callback(BUTTON_HELD, BUTTON_X, hold_x);
	api->register_button_callback(BUTTON_RELEASED, BUTTON_X, release_x);

	press_y();
	release_y();
	api->register_button_callback(BUTTON_PRESSED, BUTTON_Y, press_y);
	api->register_button_callback(BUTTON_HELD, BUTTON_Y, hold_y);
	api->register_button_callback(BUTTON_RELEASED, BUTTON_Y, release_y);
}

static void game_update()
{
	frame++;
	api->engine_log("tick\n");
	if (frame % 60 == 0)
		api->engine_log("1s\n");
}

// Keep this, this is so it knows it's a game.
__attribute__((section(".header"), used))
const game_header_t header = {
	.signature = GAME_SIGNATURE,
	.name = "Demo",
	.fps = 60,
	.init = game_init,		// the init function
	.update = game_update	// the update function
};

