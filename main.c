#include <stdint.h>
#include "engine/engine.h"

#ifndef BUILD_PC
	extern uint32_t __bss_start, __bss_end;
#endif

static const api_t *api;
static uint32_t frame;
static constexpr char name[4] = "Demo";

void on_hold(void) {
    api->engine_log("You are holding the button!\n");
}

void on_up(void) {
    api->engine_log("The button went up!\n");
}

void on_down(void) {
    api->engine_log("The button went down!\n");
}

void joyup_on_down(void) {
    api->engine_log("The JOYSTICK_UP went down!\n");
}
void joyup_on_up(void) {
	api->engine_log("The JOYSTICK_UP went up!\n");
}
void joydown_on_down(void) {
    api->engine_log("The JOYSTICK_DOWN went down!\n");
}
void joyright_on_down(void) {
    api->engine_log("The JOYSTICK_RIGHT went down!\n");
}
void joyleft_on_down(void) {
    api->engine_log("The JOYSTICK_LEFT went down!\n");
}

static void game_init(const api_t *a)
{
	// OS does this already
	#ifndef BUILD_PC
		// keep this, it clears RAM so variables init as 0.
		for (uint32_t *p = &__bss_start; p < &__bss_end; p++) *p = 0;
	#endif

	api = a;
	api->engine_log("hi from the game\n");

	api->register_button_callback(BUTTON_RELEASED, BUTTON_A, on_up);
	api->register_button_callback(BUTTON_HELD, BUTTON_A, on_hold);
	api->register_button_callback(BUTTON_PRESSED, BUTTON_A, on_down);

	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_UP, joyup_on_down);
	api->register_joystick_callback(JOYSTICK_RELEASED, JOYSTICK_UP, joyup_on_up);
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_DOWN, joydown_on_down);
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_RIGHT, joyright_on_down);
	api->register_joystick_callback(JOYSTICK_PRESSED, JOYSTICK_LEFT, joyleft_on_down);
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
	.name = name,
	.fps = 60,
	.init = game_init,		// the init function
	.update = game_update	// the update function
};

