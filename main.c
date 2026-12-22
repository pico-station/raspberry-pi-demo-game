#include <stdint.h>
#include "engine/engine.h"

extern uint32_t __bss_start, __bss_end;

static const api_t *api;
static uint32_t frame;

static void game_init(const api_t *a)
{
	// keep this, it clears RAM so variables init as 0.
	for (uint32_t *p = &__bss_start; p < &__bss_end; p++) *p = 0;

	api = a;
	api->engine_log("hi from the game\n");
}

static void game_update()
{
	frame++;
	if (frame % 60 == 0)
		api->engine_log("tick\n");
}

// Keep this, this is so it knows it's a game.
__attribute__((section(".header"), used))
const game_header_t header = {
	.signature = GAME_SIGNATURE,
	.init = game_init,		// the init function
	.update = game_update	// the update function
};

